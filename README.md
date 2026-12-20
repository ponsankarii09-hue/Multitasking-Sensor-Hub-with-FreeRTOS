<div align="center">

![header](https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=200&section=header&text=Multitasking%20Sensor%20Hub&fontSize=42&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=FreeRTOS%20%7C%20Synchronization%20%7C%20LittleFS%20%7C%20MQTT%20on%20ESP32&descAlignY=58&descSize=18)

[![Typing SVG](https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&pause=1000&color=00C2FF&center=true&vCenter=true&width=700&lines=Priority-based+FreeRTOS+multitasking;Queues%2C+mutexes+and+ISR+semaphores;Flash+logging+with+file+rotation;MQTT+with+auto-reconnect+and+offline+buffer;Real+timing+data%2C+not+guesses)](https://git.io/typing-svg)

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-Real--Time-2E8B57?style=for-the-badge)
![MQTT](https://img.shields.io/badge/MQTT-HiveMQ-660066?style=for-the-badge&logo=mqtt&logoColor=white)
![LittleFS](https://img.shields.io/badge/LittleFS-Flash%20Logging-0078D7?style=for-the-badge)
![Wokwi](https://img.shields.io/badge/Simulated%20on-Wokwi-6C5CE7?style=for-the-badge)

### 🔗 [▶ Run the live simulation on Wokwi](https://wokwi.com/projects/483843474338632705)

*The link opens the latest firmware (Week 3). Weeks 1 and 2 are in their own folders.*

</div>

---

## 📖 Table of Contents

1. [Project Overview](#-project-overview)
2. [Hardware and Wiring](#-hardware-and-wiring)
3. [Week 1: Tasks and Timing](#-week-1-tasks-and-timing)
4. [Week 2: Synchronization](#-week-2-synchronization)
5. [Week 3: LittleFS and MQTT](#-week-3-littlefs-and-mqtt)
6. [Repository Structure](#-repository-structure)
7. [How to Run](#-how-to-run)
8. [What I Learned](#-what-i-learned)

---

## 🎯 Project Overview

An ESP32 firmware project that grows over three weeks into a small but complete IoT sensor node.

| Week | Focus | Result |
|:----:|-------|--------|
| 1 | Tasks, priorities, timing measurement | 4 tasks, jitter measured in microseconds |
| 2 | Queue, mutex, semaphore | Safe data sharing, plus a demo of what breaks without a mutex |
| 3 | LittleFS logging and MQTT | Rotating log, cloud publishing, auto-reconnect, offline buffer |

---

## 🔌 Hardware and Wiring

| Component | ESP32 Pin | Note |
|-----------|-----------|------|
| MPU6050 VCC | 3V3 | Power |
| MPU6050 GND | GND | Ground |
| MPU6050 SDA | GPIO 21 | I2C data |
| MPU6050 SCL | GPIO 22 | I2C clock |
| Push button (pin 1.l) | GPIO 4 | `INPUT_PULLUP`, interrupt on FALLING |
| Push button (pin 2.r) | GND | Other side of the switch |
| LED anode (via 220 Ω) | GPIO 2 | Heartbeat LED |
| LED cathode | GND | Ground |

---

# ⏱️ Week 1: Tasks and Timing

Four FreeRTOS tasks with different priorities. No `delay()` is used anywhere. Each task measures its own real period with `micros()` timestamps.

## 🧵 Tasks

| Task | Priority | Period | Delay Method | Responsibility |
|------|:--------:|:------:|--------------|----------------|
| 🔘 `ButtonTask` | **4** | Event-driven | Semaphore wait | Handles the press signalled by the ISR |
| 📡 `SensorTask` | **3** | 100 ms | `vTaskDelayUntil` | Reads MPU6050 X, Y, Z |
| 💓 `HeartbeatTask` | **2** | 500 ms | `vTaskDelayUntil` | Toggles the LED |
| 🖥️ `ReportTask` | **1** | 1000 ms | `vTaskDelayUntil` | Prints timing statistics |

> **Why this order?** User input must feel instant, so the button is highest. Sampling must stay regular, so the sensor is next. Serial printing is slow and can wait, so reporting is lowest.

## 📊 Task Diagram

```mermaid
flowchart TD
    BTN(["🔘 Push Button<br/>GPIO 4"]) -->|"FALLING edge"| ISR["buttonISR()<br/>xSemaphoreGiveFromISR"]
    ISR -->|"binary semaphore"| B["ButtonTask<br/>Priority 4"]
    B -->|"press count"| U[/"🖥️ Serial Monitor"/]

    MPU[("📡 MPU6050<br/>I2C 21/22")] -->|"read accel"| S["SensorTask<br/>Priority 3 | 100 ms"]
    S -->|"write (mutex)"| D[("🗄️ Shared Data")]

    H["HeartbeatTask<br/>Priority 2 | 500 ms"] -->|"toggle"| L(("💡 LED GPIO 2"))
    H -->|"timestamps (mutex)"| D

    D -->|"read (mutex)"| R["ReportTask<br/>Priority 1 | 1000 ms"]
    R -->|"CSV timing log"| U

    style B fill:#e74c3c,color:#fff
    style S fill:#e67e22,color:#fff
    style H fill:#f1c40f,color:#000
    style R fill:#2ecc71,color:#fff
```

## 📈 Timing Results (about 53 s of runtime)

Period = `now_us - last_us`, measured every cycle.

| Task | Target | Average | Min | Max | Jitter (max − min) |
|------|-------:|--------:|----:|----:|-------------------:|
| 📡 Sensor | 100,000 µs | 99,999 µs | 99,940 µs | 100,006 µs | **66 µs** |
| 💓 Heartbeat | 500,000 µs | 499,994 µs | 499,446 µs | 500,000 µs | **554 µs** |
| 🖥️ Report | 1,000,000 µs | 999,999 µs | 999,965 µs | 1,000,000 µs | **35 µs** |

**Findings**
- 🎯 Every task holds its target period to better than **0.01 %** on average.
- 📉 Worst-case jitter is about **0.1 %**, so `vTaskDelayUntil()` keeps the schedule steady with no drift.
- 🧭 The accelerometer reads `0, 0, 16384`, which is 1 g on the Z axis (sensor lying flat).

**Log format (CSV):** `time_ms,task,target_us,last_us,min_us,avg_us,max_us`

```
1527,Sensor,100000,100000,99940,99993,100004
1527,Heartbeat,500000,500000,499446,499723,500000
1528,Report,1000000,999965,999965,999965,999965
```

![Week 1 serial output](sensor/logs/serial_output.png)

📄 Files: [`main.cpp`](sensor/src/main.cpp) · [`timing_log.txt`](sensor/logs/timing_log.txt)

---

# 🔐 Week 2: Synchronization

Adds a **queue**, **mutexes** and an **ISR-signalled semaphore**, and shows what breaks when the mutex is removed.

## 🧵 Tasks

| Task | Priority | Period | Role |
|------|:--------:|:------:|------|
| 🔘 ButtonTask | 4 | Event-driven | Waits on a semaphore given by the button ISR |
| 📡 SensorTask | 3 | 100 ms | Reads MPU6050 (I2C) and sends data to the queue |
| 🌡️ TempTask | 3 | 100 ms | Reads MPU6050 temperature (I2C) |
| 💓 HeartbeatTask | 2 | 500 ms | Toggles LED and prints a heartbeat line |
| 🖥️ ReportTask | 1 | Event-driven | Receives from the queue and prints to Serial |

## 📊 Architecture

```mermaid
flowchart TD
    BTN(["Button GPIO 4"]) -->|"FALLING interrupt"| ISR["buttonISR()"]
    ISR -->|"xSemaphoreGiveFromISR"| SEM{{"Binary Semaphore"}}
    SEM --> B["ButtonTask"]
    B -->|"serialMutex"| SER[/"Serial Monitor"/]

    S["SensorTask"] -->|"i2cMutex"| I2C[("MPU6050 I2C")]
    T["TempTask"] -->|"i2cMutex"| I2C
    S -->|"xQueueSend"| Q[["sensorQueue (10 items)"]]
    Q -->|"xQueueReceive"| R["ReportTask"]
    R -->|"serialMutex"| SER
    H["HeartbeatTask"] -->|"serialMutex"| SER
```

## 🔑 Synchronization Primitives

| Primitive | Used for | Problem it solves |
|-----------|----------|-------------------|
| **Queue** (`sensorQueue`) | Sensor to Report data | Safe transfer between tasks running at different rates. Data is copied, up to 10 readings are buffered, and the reporter sleeps until data arrives. |
| **Mutex** (`i2cMutex`, `serialMutex`) | I2C bus and Serial | One task at a time on a shared resource. Priority inheritance reduces priority inversion. |
| **Binary semaphore** (`btnSem`) | Button ISR to task | Keeps the ISR tiny. It only gives the semaphore, and the task does the real work. |

## 💥 What Goes Wrong Without the Mutex

A switch on the first line of the code, `#define USE_MUTEX 1` (on) or `0` (off), turns the lock macros on or off.

### ✅ Mutex ON (correct)
```
[HEARTBEAT] value=1
[REPORT] t=529 ax=0 ay=0 az=16384 temp=0.0
```
![Mutex ON](sensor/week2/mutex_on.png)

### ❌ Mutex OFF (broken)
```
[HEARTBEAT[REPORT] t=529] value= ax=01
 ay=0 az=16384 temp=0.0
```
`HeartbeatTask` and `ReportTask` print at the same time, so their characters interleave. The heartbeat line is corrupted and the report is split across two lines.

![Mutex OFF](sensor/week2/mutex_off.jpg)

### 🧠 Why it happens
`Serial.print` is called several times per line. Without a mutex, the scheduler can switch tasks between two prints, so another task writes in the middle of the line. This is a **race condition** on a shared resource. The same problem applies to the I2C bus, where interleaved transactions can return wrong sensor data.

📄 Files: [`main.cpp`](sensor/week2/main.cpp) · [`log_mutex_on.txt`](sensor/week2/log_mutex_on.txt) · [`log_mutex_off.txt`](sensor/week2/log_mutex_off.txt)

---

# 📡 Week 3: LittleFS and MQTT

The hub now logs readings to flash with timestamps, rotates the log file, and publishes every reading to an MQTT broker from its own task. Wi-Fi and MQTT reconnect automatically, and readings are buffered while offline.

## 🧵 Tasks

| Task | Priority | Period | Role |
|------|:--------:|:------:|------|
| 🔘 ButtonTask | 4 | Event-driven | Toggles a simulated network outage (for testing) |
| 📡 SensorTask | 3 | 1 s | Reads MPU6050 and sends each reading to two queues |
| 💾 LoggerTask | 2 | Event-driven | Appends readings to LittleFS and rotates the file |
| 🌐 MqttTask | 2 | 200 ms loop | Wi-Fi and MQTT reconnect, offline buffer, publishing |
| 💓 HeartbeatTask | 1 | 500 ms | Toggles the LED |

## 📊 Architecture

```mermaid
flowchart TD
    S["SensorTask<br/>1 reading/s"] -->|"logQ"| L["LoggerTask"]
    S -->|"mqttQ (buffer, 60 items)"| M["MqttTask"]
    L -->|"append CSV"| F[("LittleFS<br/>/log.csv")]
    F -->|"over 2048 bytes: rotate"| O[("/log_old.csv")]
    M -->|"Wi-Fi + MQTT"| B(["HiveMQ Broker"])
    B -->|"subscribe"| C[/"MQTTX Client"/]
    BTN(["Button"]) -->|"ISR + semaphore"| BT["ButtonTask"]
    BT -->|"forceOffline flag"| M
```

## 💾 LittleFS Logging with Rotation

- Each reading is appended to `/log.csv` as `epoch,ms,seq,ax,ay,az,temp`.
- When the file passes **2048 bytes**, `/log.csv` is renamed to `/log_old.csv` and a new file starts.
- The limit is small on purpose, so rotation is easy to see.
- On the very first run LittleFS reports a mount error. This is normal: the flash was blank, so `LittleFS.begin(true)` formats it and mounts it.

```
[LOG] seq=62 written, file=2081 bytes
[LOG] *** ROTATED #1: /log.csv -> /log_old.csv ***
[LOG] seq=63 written, file=0 bytes
```

## 🌐 MQTT Publishing

- The MQTT task is separate from sensing and logging, so a slow network cannot block them.
- Broker: `broker.hivemq.com:1883`
- Data topic: `sensorhub/sensorhub_pons2007/readings`
- Status topic: `sensorhub/sensorhub_pons2007/status` (Last Will: `offline`, then `online`)
- Payload (JSON):

```json
{"seq":16,"ms":16534,"epoch":1797767842,"ax":0,"ay":0,"az":16384,"temp":24.0}
```

## 🔁 Automatic Reconnect and Offline Buffer

- Wi-Fi is retried every 8 s. MQTT is retried every 3 s.
- While offline, readings stay in a queue (60 items). If it fills, the oldest reading is dropped.
- After reconnecting, the buffer is sent oldest first, so no `seq` numbers are missing.
- Tested two ways: with the circuit button (simulated outage) and by pausing and resuming the simulation.

```
[BUTTON] simulated network OFFLINE
[NET] now OFFLINE, buffered=1
[BUTTON] simulated network ONLINE
[MQTT] connected
[NET] now ONLINE, buffered=2
[MQTT] published seq=8 (left in buffer=1)
[MQTT] published seq=9 (left in buffer=0)
```

## 📸 Data Arriving in the MQTT Client

MQTTX connected to `broker.hivemq.com` and subscribed to `sensorhub/sensorhub_pons2007/#`:

![MQTTX received data](sensor/week3/mqtt_received.png)

Serial monitor showing the file rotation:

![Serial log with rotation](sensor/week3/serial_log.png)

📄 Files: [`main.cpp`](sensor/week3/main.cpp) · [`serial_log.txt`](sensor/week3/serial_log.txt)

## ✅ Week 3 Checklist

| Requirement | Done | Evidence |
|-------------|:----:|----------|
| Log to LittleFS with timestamp and rotation | ✅ | `ROTATED #1` line |
| MQTT publish from its own task | ✅ | `MqttTask`, MQTTX screenshot |
| Auto reconnect and offline buffer | ✅ | `OFFLINE`, then `published seq=8, 9` |
| Data shown in an MQTT client | ✅ | `mqtt_received.png` |

---

## 📁 Repository Structure

```
repository/
├── README.md
└── sensor/
    ├── src/
    │   └── main.cpp              # Week 1 firmware
    ├── logs/
    │   ├── timing_log.txt        # Week 1 timing log
    │   └── serial_output.png     # Week 1 screenshot
    ├── week2/
    │   ├── main.cpp              # Week 2 firmware
    │   ├── log_mutex_on.txt
    │   ├── log_mutex_off.txt
    │   ├── mutex_on.png
    │   └── mutex_off.jpg
    └── week3/
        ├── main.cpp              # Week 3 firmware
        ├── serial_log.txt
        ├── serial_log.png
        └── mqtt_received.png
```

---

## 🚀 How to Run

1. Open the [Wokwi simulation](https://wokwi.com/projects/483843474338632705) (runs the Week 3 firmware).
2. Click the green **Play** button and watch the **Serial Monitor**.
3. Open [mqttx.app/web-client](https://mqttx.app/web-client) and connect to `broker.hivemq.com`, port `8884`, path `/mqtt`, SSL on.
4. Subscribe to `sensorhub/sensorhub_pons2007/#` to see the readings arrive.
5. Click the circuit's green button to simulate a network outage, then click again to watch the buffered readings arrive in order.

To run an earlier week, paste that week's `main.cpp` into the Wokwi `sketch.ino`.
To run on real hardware, build the firmware with the Arduino-ESP32 core and use the wiring table above.

---

## 🧠 What I Learned

- 🔹 Preemptive, priority-based scheduling, and measuring jitter with real data
- 🔹 Why `vTaskDelayUntil()` prevents drift compared with `vTaskDelay()`
- 🔹 Passing data safely with queues, and protecting shared buses with mutexes
- 🔹 Keeping an ISR tiny and moving the work into a task
- 🔹 Reproducing a race condition, then fixing it with a mutex
- 🔹 Rotating logs on flash with LittleFS
- 🔹 Building a resilient MQTT client with auto-reconnect, Last Will and an offline buffer

---

<div align="center">

### 🛠️ Built With

ESP32 · FreeRTOS · Arduino-ESP32 · LittleFS · PubSubClient · HiveMQ · MQTTX · Wokwi · Git and GitHub

![footer](https://capsule-render.vercel.app/api?type=waving&color=0:2c5364,100:0f2027&height=100&section=footer)

</div>
