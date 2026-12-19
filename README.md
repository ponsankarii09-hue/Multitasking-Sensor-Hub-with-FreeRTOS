<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:141E30,50:243B55,100:00C9FF&height=220&section=header&text=MULTITASKING%20SENSOR%20HUB&fontSize=35&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=Real-Time%20Embedded%20Systems%20with%20FreeRTOS&descAlignY=60&descSize=16" width="100%"/>

<br>

# ⚡ MULTITASKING SENSOR HUB
### Real-Time Embedded Systems | ESP32 | FreeRTOS

<p>
  <img src="https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge&logo=espressif"/>
  <img src="https://img.shields.io/badge/RTOS-FreeRTOS-green?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Framework-Arduino-00979D?style=for-the-badge&logo=arduino"/>
  <img src="https://img.shields.io/badge/Simulation-Wokwi-purple?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=cplusplus"/>
</p>

**Building intelligent multitasking systems, one task at a time.**

<br>

<a href="PASTE_YOUR_WOKWI_SHARE_LINK_HERE">
<img src="https://img.shields.io/badge/▶_LIVE_SIMULATION-Launch_in_Wokwi-00C9FF?style=for-the-badge"/>
</a>

</div>

---

## 🌟 Project Overview

Welcome to the **Multitasking Sensor Hub with FreeRTOS**!

This project demonstrates the implementation of a real-time multitasking embedded system using an ESP32 microcontroller and FreeRTOS.

The system integrates an MPU6050 motion sensor, LED indicator and push button to demonstrate concurrent task execution, real-time scheduling and inter-task communication.

Throughout the project, different synchronization mechanisms are implemented and tested to understand how multiple tasks safely communicate and access shared hardware resources.

### 🎯 Project Objectives

- Implement concurrent tasks using FreeRTOS.
- Understand priority-based task scheduling.
- Collect and report sensor readings.
- Measure task execution periods using timestamps.
- Implement queues, mutexes and binary semaphores.
- Identify and demonstrate race conditions.
- Build a reliable and synchronized embedded system.

---

# 📚 WEEK 01 — FreeRTOS Multitasking

## 🚀 Implementation

The first phase focuses on creating a multitasking environment with independent tasks running at different priorities.

### ⚙️ Implemented Tasks

| Task | Priority | Period | Function |
|---|:---:|:---:|---|
| ButtonTask | 4 | Event-driven | Handles button interrupts |
| SensorTask | 3 | 100 ms | Reads MPU6050 accelerometer |
| HeartbeatTask | 2 | 500 ms | Blinks the LED |
| ReportTask | 1 | 1000 ms | Reports sensor and timing data |

### ✨ Key Features

- Four concurrent FreeRTOS tasks.
- Priority-based task scheduling.
- Periodic execution using `vTaskDelayUntil()`.
- Button handling using interrupt-driven signalling.
- Timestamp measurement using `micros()`.
- Minimum, maximum and average period calculations.
- Shared data protection using a mutex.

## 📊 Task Architecture

```mermaid
flowchart TD
    A["ESP32 Microcontroller"]

    A --> S["SensorTask<br/>Priority 3<br/>100 ms"]
    A --> H["HeartbeatTask<br/>Priority 2<br/>500 ms"]
    A --> R["ReportTask<br/>Priority 1<br/>1000 ms"]
    A --> B["ButtonTask<br/>Priority 4"]

    S --> D[("Shared Sensor Data<br/>Timing Statistics")]
    H --> L["LED Indicator"]
    D --> R
    R --> U["Serial Monitor"]
    B --> U

    style S fill:#00B4D8,color:#fff
    style H fill:#F9A826,color:#000
    style R fill:#7B61FF,color:#fff
    style B fill:#E84393,color:#fff
```

## ⏱️ Real-Time Performance Measurement

Task periods are calculated using microsecond timestamps.

```cpp
period = current_timestamp - previous_timestamp;
```

The system records:

- Last measured period
- Minimum period
- Average period
- Maximum period

### 📈 Observed Timing Results

| Task | Target | Average Period |
|---|---:|---:|
| SensorTask | 100000 µs | 99999 µs |
| HeartbeatTask | 500000 µs | 499994 µs |
| ReportTask | 1000000 µs | 999999 µs |

These are observed simulation measurements from the initial test run.

### 📂 Week 1 Deliverables

- [Firmware Source Code](sensor/src/main.cpp)
- [Timing Log](sensor/logs/timing_log.txt)
- [Serial Monitor Screenshot](sensor/logs/serial_output.png)

---

# 🔄 WEEK 02 — Synchronization in FreeRTOS

## 🧠 Introduction

The second phase extends the sensor hub by introducing synchronization mechanisms.

When multiple tasks execute concurrently, they may need to access the same resources or exchange information.

Without proper synchronization, race conditions, corrupted output and inconsistent sensor readings can occur.

To address these problems, three important FreeRTOS synchronization primitives are implemented.

### 🔐 Synchronization Mechanisms

| Primitive | Implementation | Purpose |
|---|---|---|
| Queue | `sensorQueue` | Transfers sensor readings |
| Mutex | `i2cMutex`, `serialMutex` | Protects shared resources |
| Binary Semaphore | `btnSem` | Signals button events from ISR |

## 1. 📬 Queue — Inter-Task Communication

**Purpose:** Transfer sensor readings from SensorTask to ReportTask.

The sensor task collects accelerometer and temperature information and sends it to a FreeRTOS queue.

The reporting task receives the data and displays it through the Serial Monitor.

### Functions Used

```cpp
xQueueCreate()
xQueueSend()
xQueueReceive()
```

### Advantages

- Safe communication between tasks.
- Prevents direct dependency on shared global variables.
- Temporarily stores sensor messages.
- Allows the receiving task to wait for incoming data.

## 2. 🔒 Mutex — Shared Resource Protection

**Purpose:** Prevent simultaneous access to shared resources.

Two mutexes are implemented:

**I2C Mutex**
- Protects communication with the MPU6050.
- Prevents multiple tasks from accessing the I2C bus simultaneously.

**Serial Mutex**
- Protects Serial Monitor output.
- Prevents messages from different tasks from mixing together.

### Functions Used

```cpp
xSemaphoreCreateMutex()
xSemaphoreTake()
xSemaphoreGive()
```

### Mutex ON vs Mutex OFF

The project includes an experimental comparison.

| Mutex ON ✅ | Mutex OFF ❌ |
|---|---|
| Complete messages | Interleaved messages |
| Organized output | Corrupted output |
| Protected Serial access | Race condition |
| Reliable reporting | Unpredictable output |

### ✅ Mutex Enabled

```text
[HEARTBEAT] value=1
[REPORT] t=529 ax=0 ay=0 az=16384 temp=0.0
```

![Mutex Enabled](sensor/week2/mutex_on.png)

### ❌ Mutex Disabled

```text
[HEARTBEAT[REPORT] t=529] value= ax=01
ay=0 az=16384 temp=0.0
```

![Mutex Disabled](sensor/week2/mutex_off.jpg)

**Observation:** Without the mutex, multiple tasks write to Serial simultaneously. Their output becomes interleaved, demonstrating a race condition.

## 3. 🚨 Binary Semaphore — Interrupt Handling

**Purpose:** Communicate button events from an interrupt service routine to a FreeRTOS task.

The push button is connected to GPIO 4.

When the button is pressed:

1. The interrupt detects a falling edge.
2. The ISR gives a binary semaphore.
3. ButtonTask receives the semaphore.
4. The task performs debounce handling.
5. The button press count is updated.
6. The result is printed to Serial.

### Functions Used

```cpp
xSemaphoreCreateBinary()
xSemaphoreGiveFromISR()
xSemaphoreTake()
portYIELD_FROM_ISR()
```

**Important:** The ISR performs minimal work. Processing and printing are handled inside ButtonTask.

## 📊 Week 2 System Architecture

```mermaid
flowchart TD

    MPU["MPU6050 Sensor"]

    MPU --> S["SensorTask"]
    MPU --> T["TempTask"]

    S -->|"xQueueSend"| Q[["Sensor Queue"]]
    Q -->|"xQueueReceive"| R["ReportTask"]

    S --> IM["I2C Mutex"]
    T --> IM

    BTN["Push Button GPIO 4"]
    BTN --> ISR["Button ISR"]
    ISR -->|"Give From ISR"| SEM{{"Binary Semaphore"}}
    SEM --> B["ButtonTask"]

    H["HeartbeatTask"]

    R --> SM["Serial Mutex"]
    B --> SM
    H --> SM

    SM --> SERIAL["Serial Monitor"]

    style Q fill:#00B4D8,color:#fff
    style IM fill:#F9A826,color:#000
    style SEM fill:#E84393,color:#fff
    style SERIAL fill:#2ECC71,color:#fff
```

---

## 🧪 Experimental Comparison

The synchronization experiment demonstrates why mutex protection is important.

| Experiment | Configuration | Observation |
|---|---|---|
| Test 1 | Mutex ON | Serial messages remain organized |
| Test 2 | Mutex OFF | Serial messages become interleaved |
| Test 3 | Button interrupt | Button events are detected |
| Test 4 | Queue communication | Sensor data reaches ReportTask |

### 📁 Week 2 Deliverables

- [Week 2 Firmware](sensor/week2/main.cpp)
- [Mutex ON Log](sensor/week2/log_mutex_on.txt)
- [Mutex OFF Log](sensor/week2/log_mutex_off.txt)
- [Mutex ON Screenshot](sensor/week2/mutex_on.png)
- [Mutex OFF Screenshot](sensor/week2/mutex_off.jpg)

---

# 🔌 Hardware Configuration

The project uses the following components:

| Component | Connection |
|---|---|
| ESP32 DevKit | Main controller |
| MPU6050 VCC | 3.3V |
| MPU6050 GND | GND |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| Push Button | GPIO 4 |
| LED | GPIO 2 |
| LED Resistor | 220 Ω |

---

# 🛠️ Technologies & Tools

<div align="center">

<img src="https://skillicons.dev/icons?i=cpp,arduino,git,github,vscode" />

<br><br>

![ESP32](https://img.shields.io/badge/ESP32-Microcontroller-red?style=flat-square)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-RTOS-green?style=flat-square)
![Wokwi](https://img.shields.io/badge/Wokwi-Simulation-purple?style=flat-square)
![I2C](https://img.shields.io/badge/I2C-Communication-blue?style=flat-square)

</div>

---

# 📁 Repository Structure

```text
MULTITASKING-SENSOR-HUB/
│
├── README.md
│
└── sensor/
    │
    ├── src/
    │   └── main.cpp
    │
    ├── logs/
    │   ├── timing_log.txt
    │   └── serial_output.png
    │
    └── week2/
        ├── main.cpp
        ├── log_mutex_on.txt
        ├── log_mutex_off.txt
        ├── mutex_on.png
        └── mutex_off.jpg
```

---

# 🎓 Learning Outcomes

Through these two project phases, the following embedded systems concepts were explored:

- Real-time operating systems and multitasking.
- Priority-based scheduling.
- Periodic task execution.
- Timestamp-based performance measurement.
- Inter-task communication using queues.
- Shared resource protection using mutexes.
- Interrupt-driven event handling.
- Binary semaphore signalling.
- Race conditions and synchronization.
- Practical debugging using simulation logs.

---

# 🚀 Future Improvements

- Integrate additional environmental sensors.
- Add Wi-Fi-based remote monitoring.
- Publish sensor readings through MQTT.
- Develop a real-time graphical monitoring dashboard.
- Implement additional FreeRTOS tasks.
- Explore task watchdogs and system reliability.

---

<div align="center">

## 💡 BUILD. EXPERIMENT. SYNCHRONIZE. INNOVATE.

**Exploring the power of real-time embedded systems with FreeRTOS.**

<br>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:00C9FF,50:243B55,100:141E30&height=120&section=footer&animation=fadeIn" width="100%"/>

**MULTITASKING SENSOR HUB | ESP32 + FreeRTOS**

</div>
