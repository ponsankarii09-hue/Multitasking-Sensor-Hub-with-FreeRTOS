#include <Arduino.h>
#include <Wire.h>

#define LED_PIN  2
#define BTN_PIN  4
#define MPU_ADDR 0x68

#define SENSOR_PERIOD_MS    100
#define HEARTBEAT_PERIOD_MS 500
#define REPORT_PERIOD_MS    1000

#define PRIO_BUTTON    4
#define PRIO_SENSOR    3
#define PRIO_HEARTBEAT 2
#define PRIO_REPORT    1

typedef struct {
  uint32_t last_us, period_us, min_us, max_us, count;
  uint64_t sum_us;
  bool started;
} TaskStats;

static TaskStats sensorStats, hbStats, repStats;
static SemaphoreHandle_t dataMutex;
static SemaphoreHandle_t btnSem;
static volatile int16_t ax = 0, ay = 0, az = 0;
static volatile uint32_t btnCount = 0;

static void initStats(TaskStats *s) {
  memset(s, 0, sizeof(TaskStats));
  s->min_us = UINT32_MAX;
}

static void updateStats(TaskStats *s) {
  uint32_t now = (uint32_t)micros();
  xSemaphoreTake(dataMutex, portMAX_DELAY);
  if (s->started) {
    uint32_t p = now - s->last_us;
    s->period_us = p;
    if (p < s->min_us) s->min_us = p;
    if (p > s->max_us) s->max_us = p;
    s->sum_us += p;
    s->count++;
  }
  s->started = true;
  s->last_us = now;
  xSemaphoreGive(dataMutex);
}

void IRAM_ATTR buttonISR() {
  BaseType_t woken = pdFALSE;
  xSemaphoreGiveFromISR(btnSem, &woken);
  if (woken) portYIELD_FROM_ISR();
}

void ButtonTask(void *pv) {
  for (;;) {
    if (xSemaphoreTake(btnSem, portMAX_DELAY) == pdTRUE) {
      vTaskDelay(pdMS_TO_TICKS(50));
      btnCount++;
      Serial.printf("[BUTTON] pressed, count=%lu\n", (unsigned long)btnCount);
      xSemaphoreTake(btnSem, 0);
    }
  }
}

void SensorTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  for (;;) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 6, true);
    int16_t x = (Wire.read() << 8) | Wire.read();
    int16_t y = (Wire.read() << 8) | Wire.read();
    int16_t z = (Wire.read() << 8) | Wire.read();
    xSemaphoreTake(dataMutex, portMAX_DELAY);
    ax = x; ay = y; az = z;
    xSemaphoreGive(dataMutex);
    updateStats(&sensorStats);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(SENSOR_PERIOD_MS));
  }
}

void HeartbeatTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  for (;;) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    updateStats(&hbStats);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(HEARTBEAT_PERIOD_MS));
  }
}

static void printStats(const char *name, uint32_t target_ms, TaskStats *s) {
  Serial.printf("%lu,%s,%lu,%lu,%lu,%lu,%lu\n",
    (unsigned long)millis(), name, (unsigned long)(target_ms * 1000UL),
    (unsigned long)s->period_us,
    (unsigned long)(s->count ? s->min_us : 0),
    (unsigned long)(s->count ? (uint32_t)(s->sum_us / s->count) : 0),
    (unsigned long)s->max_us);
}

void ReportTask(void *pv) {
  TickType_t lastWake = xTaskGetTickCount();
  Serial.println("time_ms,task,target_us,last_us,min_us,avg_us,max_us");
  for (;;) {
    updateStats(&repStats);
    TaskStats s, h, r;
    int16_t x, y, z;
    xSemaphoreTake(dataMutex, portMAX_DELAY);
    s = sensorStats; h = hbStats; r = repStats;
    x = ax; y = ay; z = az;
    xSemaphoreGive(dataMutex);
    printStats("Sensor",    SENSOR_PERIOD_MS,    &s);
    printStats("Heartbeat", HEARTBEAT_PERIOD_MS, &h);
    printStats("Report",    REPORT_PERIOD_MS,    &r);
    Serial.printf("ACCEL,%d,%d,%d\n", x, y, z);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(REPORT_PERIOD_MS));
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

  dataMutex = xSemaphoreCreateMutex();
  btnSem = xSemaphoreCreateBinary();
  initStats(&sensorStats); initStats(&hbStats); initStats(&repStats);

  attachInterrupt(digitalPinToInterrupt(BTN_PIN), buttonISR, FALLING);

  xTaskCreate(ButtonTask,    "Button",    2048, NULL, PRIO_BUTTON,    NULL);
  xTaskCreate(SensorTask,    "Sensor",    4096, NULL, PRIO_SENSOR,    NULL);
  xTaskCreate(HeartbeatTask, "Heartbeat", 2048, NULL, PRIO_HEARTBEAT, NULL);
  xTaskCreate(ReportTask,    "Report",    4096, NULL, PRIO_REPORT,    NULL);
}

void loop() {
  vTaskDelete(NULL);
}