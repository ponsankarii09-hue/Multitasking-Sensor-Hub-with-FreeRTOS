#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <LittleFS.h>
#include <stdarg.h>

// ======== CHANGE THIS to something unique (letters/numbers only) ========
#define MY_ID "sensorhub_pons2007"
// ========================================================================

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASS ""
#define MQTT_HOST "broker.hivemq.com"
#define MQTT_PORT 1883

#define LED_PIN  2
#define BTN_PIN  4
#define MPU_ADDR 0x68

#define LOG_FILE      "/log.csv"
#define LOG_OLD       "/log_old.csv"
#define LOG_MAX_BYTES 2048          // small on purpose, so rotation is easy to see

typedef struct {
  uint32_t seq;
  uint32_t ms;
  uint32_t epoch;
  int16_t  ax, ay, az;
  int16_t  temp10;
} Reading;

static QueueHandle_t     logQ, mqttQ;
static SemaphoreHandle_t serialMutex, btnSem;
static volatile bool     forceOffline = false;
static volatile uint32_t dropped = 0, published = 0, rotations = 0;

static WiFiClient   net;
static PubSubClient mqtt(net);
static String topicData, topicStatus;

// ---------- thread-safe print ----------
static void logPrintf(const char *fmt, ...) {
  char b[200];
  va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a);
  xSemaphoreTake(serialMutex, portMAX_DELAY);
  Serial.println(b);
  xSemaphoreGive(serialMutex);
}

static uint32_t nowEpoch() {
  time_t t = time(nullptr);
  return (t > 1700000000) ? (uint32_t)t : 0;
}

// queue helper: if full, drop the OLDEST item and keep the newest
static void pushDropOldest(QueueHandle_t q, const Reading &r) {
  if (xQueueSend(q, &r, 0) != pdTRUE) {
    Reading junk;
    xQueueReceive(q, &junk, 0);
    xQueueSend(q, &r, 0);
    dropped++;
  }
}

// ---------- button ISR -> semaphore ----------
void IRAM_ATTR buttonISR() {
  BaseType_t woken = pdFALSE;
  xSemaphoreGiveFromISR(btnSem, &woken);
  if (woken) portYIELD_FROM_ISR();
}

void ButtonTask(void *pv) {
  for (;;) {
    if (xSemaphoreTake(btnSem, portMAX_DELAY) == pdTRUE) {
      vTaskDelay(pdMS_TO_TICKS(50));
      xSemaphoreTake(btnSem, 0);
      forceOffline = !forceOffline;
      logPrintf("[BUTTON] simulated network %s", forceOffline ? "OFFLINE" : "ONLINE");
    }
  }
}

// ---------- sensor: 1 reading per second ----------
void SensorTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  uint32_t seq = 0;
  for (;;) {
    uint8_t b[14];
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14, (uint8_t)true);
    for (int i = 0; i < 14; i++) b[i] = Wire.read();

    Reading r;
    r.seq    = ++seq;
    r.ms     = millis();
    r.epoch  = nowEpoch();
    r.ax     = (b[0] << 8) | b[1];
    r.ay     = (b[2] << 8) | b[3];
    r.az     = (b[4] << 8) | b[5];
    int16_t t = (b[6] << 8) | b[7];
    r.temp10 = (int16_t)((t / 340.0 + 36.53) * 10);

    pushDropOldest(logQ,  r);
    pushDropOldest(mqttQ, r);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000));
  }
}

// ---------- LittleFS logger with rotation ----------
void LoggerTask(void *pv) {
  Reading r;
  for (;;) {
    if (xQueueReceive(logQ, &r, portMAX_DELAY) != pdTRUE) continue;

    File f = LittleFS.open(LOG_FILE, FILE_APPEND);
    if (!f) { logPrintf("[LOG] open failed"); continue; }
    f.printf("%lu,%lu,%lu,%d,%d,%d,%.1f\n",
             (unsigned long)r.epoch, (unsigned long)r.ms, (unsigned long)r.seq,
             r.ax, r.ay, r.az, r.temp10 / 10.0);
    size_t sz = f.size();
    f.close();

    logPrintf("[LOG] seq=%lu written, file=%u bytes", (unsigned long)r.seq, (unsigned)sz);

    if (sz > LOG_MAX_BYTES) {
      LittleFS.remove(LOG_OLD);
      LittleFS.rename(LOG_FILE, LOG_OLD);
      rotations++;
      logPrintf("[LOG] *** ROTATED #%lu: %s -> %s ***",
                (unsigned long)rotations, LOG_FILE, LOG_OLD);
    }
  }
}

// ---------- MQTT task: Wi-Fi + MQTT reconnect, offline buffer ----------
void MqttTask(void *pv) {
  WiFi.mode(WIFI_STA);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(256);

  uint32_t lastWifi = 0, lastMqtt = 0;
  bool wifiStarted = false, ntpStarted = false, wasOnline = false;
  String clientId = String(MY_ID) + "_" + String((uint32_t)esp_random(), HEX);

  for (;;) {
    bool online = false;

    if (forceOffline) {
      if (mqtt.connected()) mqtt.disconnect();
    } else if (WiFi.status() != WL_CONNECTED) {
      if (!wifiStarted || millis() - lastWifi > 8000) {
        logPrintf("[WIFI] connecting to %s ...", WIFI_SSID);
        WiFi.disconnect();
        WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
        wifiStarted = true;
        lastWifi = millis();
      }
    } else {
      if (!ntpStarted) {
        configTime(0, 0, "pool.ntp.org");
        ntpStarted = true;
        logPrintf("[WIFI] connected, IP=%s", WiFi.localIP().toString().c_str());
      }
      if (!mqtt.connected() && millis() - lastMqtt > 3000) {
        lastMqtt = millis();
        logPrintf("[MQTT] connecting to %s ...", MQTT_HOST);
        if (mqtt.connect(clientId.c_str(), NULL, NULL,
                         topicStatus.c_str(), 0, true, "offline")) {
          mqtt.publish(topicStatus.c_str(), "online", true);
          logPrintf("[MQTT] connected");
        } else {
          logPrintf("[MQTT] failed, rc=%d, retry in 3 s", mqtt.state());
        }
      }
      if (mqtt.connected()) { mqtt.loop(); online = true; }
    }

    if (online != wasOnline) {
      wasOnline = online;
      logPrintf("[NET] now %s, buffered=%u",
                online ? "ONLINE" : "OFFLINE", (unsigned)uxQueueMessagesWaiting(mqttQ));
    }

    // drain the buffer (oldest first) while online
    if (online) {
      Reading r;
      int n = 0;
      while (n < 10 && xQueuePeek(mqttQ, &r, 0) == pdTRUE) {
        char js[200];
        snprintf(js, sizeof js,
          "{\"seq\":%lu,\"ms\":%lu,\"epoch\":%lu,\"ax\":%d,\"ay\":%d,\"az\":%d,\"temp\":%.1f}",
          (unsigned long)r.seq, (unsigned long)r.ms, (unsigned long)r.epoch,
          r.ax, r.ay, r.az, r.temp10 / 10.0);
        if (mqtt.publish(topicData.c_str(), js)) {
          xQueueReceive(mqttQ, &r, 0);
          published++;
          logPrintf("[MQTT] published seq=%lu (left in buffer=%u)",
                    (unsigned long)r.seq, (unsigned)uxQueueMessagesWaiting(mqttQ));
          n++;
        } else break;
      }
    } else if (uxQueueMessagesWaiting(mqttQ) > 0 && (millis() % 5000) < 200) {
      logPrintf("[BUFFER] offline, holding %u readings (dropped=%lu)",
                (unsigned)uxQueueMessagesWaiting(mqttQ), (unsigned long)dropped);
    }

    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void HeartbeatTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  for (;;) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);

  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  serialMutex = xSemaphoreCreateMutex();
  btnSem      = xSemaphoreCreateBinary();
  logQ  = xQueueCreate(20, sizeof(Reading));
  mqttQ = xQueueCreate(60, sizeof(Reading));

  topicData   = String("sensorhub/") + MY_ID + "/readings";
  topicStatus = String("sensorhub/") + MY_ID + "/status";

  if (!LittleFS.begin(true)) {
    Serial.println("[LOG] LittleFS mount FAILED");
  } else {
    Serial.println("[LOG] LittleFS mounted");
  }
  Serial.printf("Data topic  : %s\n", topicData.c_str());
  Serial.printf("Status topic: %s\n", topicStatus.c_str());

  attachInterrupt(digitalPinToInterrupt(BTN_PIN), buttonISR, FALLING);

  xTaskCreate(ButtonTask,    "Button",    3072, NULL, 4, NULL);
  xTaskCreate(SensorTask,    "Sensor",    4096, NULL, 3, NULL);
  xTaskCreate(LoggerTask,    "Logger",    4096, NULL, 2, NULL);
  xTaskCreate(MqttTask,      "Mqtt",      6144, NULL, 2, NULL);
  xTaskCreate(HeartbeatTask, "Heartbeat", 2048, NULL, 1, NULL);
}

void loop() {
  vTaskDelete(NULL);
}