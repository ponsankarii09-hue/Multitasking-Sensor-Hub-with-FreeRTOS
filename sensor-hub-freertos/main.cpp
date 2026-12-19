#include <Arduino.h>
#include <Wire.h>

// 1 = mutex ON (correct), 0 = mutex OFF (shows the failure)
#define USE_MUTEX 1

#define LED_PIN  2
#define BTN_PIN  4
#define MPU_ADDR 0x68

#if USE_MUTEX
  #define LOCK(m)   xSemaphoreTake(m, portMAX_DELAY)
  #define UNLOCK(m) xSemaphoreGive(m)
#else
  #define LOCK(m)
  #define UNLOCK(m)
#endif

typedef struct {
  int16_t  ax, ay, az;
  int16_t  temp_c10;
  uint32_t ts_ms;
} SensorMsg;

static QueueHandle_t     sensorQueue;
static SemaphoreHandle_t serialMutex, i2cMutex, btnSem;
static volatile int16_t  tempC10 = 0;
static volatile uint32_t droppedMsgs = 0;

// ---------- I2C read (protected by i2cMutex) ----------
static void mpuRead(uint8_t reg, uint8_t n, uint8_t *buf) {
  LOCK(i2cMutex);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  vTaskDelay(1);                       // widens the race window for the demo
  Wire.requestFrom((uint8_t)MPU_ADDR, n, (uint8_t)true);
  for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
  UNLOCK(i2cMutex);
}

// ---------- Serial print helpers (protected by serialMutex) ----------
static void logLine(const char *tag, uint32_t value) {
  LOCK(serialMutex);
  Serial.print("[");            vTaskDelay(1);
  Serial.print(tag);            vTaskDelay(1);
  Serial.print("] value=");     vTaskDelay(1);
  Serial.println(value);
  UNLOCK(serialMutex);
}

static void logSensor(const SensorMsg &m) {
  LOCK(serialMutex);
  Serial.print("[REPORT] t=");  Serial.print(m.ts_ms);   vTaskDelay(1);
  Serial.print(" ax=");         Serial.print(m.ax);      vTaskDelay(1);
  Serial.print(" ay=");         Serial.print(m.ay);      vTaskDelay(1);
  Serial.print(" az=");         Serial.print(m.az);      vTaskDelay(1);
  Serial.print(" temp=");       Serial.println(m.temp_c10 / 10.0, 1);
  UNLOCK(serialMutex);
}

// ---------- Button ISR: gives a semaphore ----------
void IRAM_ATTR buttonISR() {
  BaseType_t woken = pdFALSE;
  xSemaphoreGiveFromISR(btnSem, &woken);
  if (woken) portYIELD_FROM_ISR();
}

// ---------- Tasks ----------
void ButtonTask(void *pv) {
  uint32_t count = 0;
  for (;;) {
    if (xSemaphoreTake(btnSem, portMAX_DELAY) == pdTRUE) {
      vTaskDelay(pdMS_TO_TICKS(50));   // debounce
      xSemaphoreTake(btnSem, 0);
      count++;
      logLine("BUTTON", count);
    }
  }
}

void SensorTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  uint8_t b[6];
  for (;;) {
    mpuRead(0x3B, 6, b);
    SensorMsg m;
    m.ax = (b[0] << 8) | b[1];
    m.ay = (b[2] << 8) | b[3];
    m.az = (b[4] << 8) | b[5];
    m.temp_c10 = tempC10;
    m.ts_ms = millis();
    if (xQueueSend(sensorQueue, &m, 0) != pdTRUE) droppedMsgs++;
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100));
  }
}

void TempTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  uint8_t b[2];
  for (;;) {
    mpuRead(0x41, 2, b);
    int16_t raw = (b[0] << 8) | b[1];
    tempC10 = (int16_t)((raw / 340.0 + 36.53) * 10);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100));
  }
}

void HeartbeatTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  uint32_t n = 0;
  for (;;) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    logLine("HEARTBEAT", ++n);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(500));
  }
}

void ReportTask(void *pv) {
  SensorMsg m;
  for (;;) {
    if (xQueueReceive(sensorQueue, &m, portMAX_DELAY) == pdTRUE) {
      logSensor(m);
    }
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

  sensorQueue = xQueueCreate(10, sizeof(SensorMsg));
  serialMutex = xSemaphoreCreateMutex();
  i2cMutex    = xSemaphoreCreateMutex();
  btnSem      = xSemaphoreCreateBinary();

  Serial.println(USE_MUTEX ? "=== MUTEX ON ===" : "=== MUTEX OFF ===");

  attachInterrupt(digitalPinToInterrupt(BTN_PIN), buttonISR, FALLING);

  xTaskCreate(ButtonTask,    "Button",    3072, NULL, 4, NULL);
  xTaskCreate(SensorTask,    "Sensor",    4096, NULL, 3, NULL);
  xTaskCreate(TempTask,      "Temp",      3072, NULL, 3, NULL);
  xTaskCreate(HeartbeatTask, "Heartbeat", 3072, NULL, 2, NULL);
  xTaskCreate(ReportTask,    "Report",    4096, NULL, 1, NULL);
}

void loop() {
  vTaskDelete(NULL);
}