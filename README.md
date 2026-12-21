<div align="center">

# 🌌 ESP32 MULTITASKING SENSOR HUB
### Real-Time Embedded System | FreeRTOS | IoT | MQTT

<p>
  <img src="https://img.shields.io/badge/ESP32-Microcontroller-E7352C?style=for-the-badge&logo=espressif&logoColor=white">
  <img src="https://img.shields.io/badge/FreeRTOS-Multitasking-6DB33F?style=for-the-badge">
  <img src="https://img.shields.io/badge/IoT-MQTT-7B42BC?style=for-the-badge">
  <img src="https://img.shields.io/badge/Storage-LittleFS-00A6A6?style=for-the-badge">
  <img src="https://img.shields.io/badge/Status-Completed-success?style=for-the-badge">
</p>

**One ESP32. Multiple concurrent tasks. One connected real-time system.**

A multitasking sensor hub built using FreeRTOS, combining sensor acquisition, task synchronization, local data logging, MQTT communication, watchdog recovery and system health monitoring.

<br>

[ 🚀 VIEW SOURCE CODE ](https://github.com/ponsankarii09-hue/Multitasking-Sensor-Hub-with-FreeRTOS)

[ ⚡ OPEN WOKWI SIMULATION ](https://wokwi.com/projects/483843474338632705)

</div>

---

## ✨ PROJECT OVERVIEW

What happens when multiple embedded operations need to run at the same time without interfering with each other?

This project explores that challenge by building a **real-time multitasking sensor hub using ESP32 and FreeRTOS**.

Instead of executing every operation sequentially inside one loop, the system divides its responsibilities into independent FreeRTOS tasks. These tasks cooperate through queues, mutexes and semaphores to exchange information and safely access shared resources.

The sensor hub continuously collects motion and temperature data, processes readings, reports system activity, stores information locally and publishes sensor updates through MQTT.

It also monitors its own health using watchdog supervision, stack monitoring and heap measurements.

<div align="center">

### 🪐 THE SYSTEM AT A GLANCE

| 📡 SENSING | ⚙️ PROCESSING | 💾 STORAGE | ☁️ CONNECTIVITY | 🛡️ RELIABILITY |
|:---:|:---:|:---:|:---:|:---:|
| MPU6050 | FreeRTOS | LittleFS | MQTT | Watchdog |
| Motion data | Tasks | CSV logs | Wi-Fi | Recovery |
| Temperature | Synchronization | Log rotation | Broker | Heap monitoring |

</div>

---

## 🎯 PROJECT OBJECTIVES

- Implement concurrent operations using FreeRTOS tasks.
- Schedule periodic tasks with predictable execution intervals.
- Coordinate communication between tasks using queues.
- Protect shared hardware and serial resources using mutexes.
- Handle external button interrupts using a binary semaphore.
- Collect and report sensor readings continuously.
- Store sensor data locally using LittleFS.
- Publish sensor readings through MQTT.
- Maintain connectivity through reconnection mechanisms.
- Detect task failures and recover using watchdog supervision.
- Monitor stack usage and available heap memory.
- Evaluate long-running system stability through a soak test.

---

## 🧠 SYSTEM ARCHITECTURE

The project is designed as one connected embedded system. Each task performs a specific responsibility while cooperating with the remaining tasks through FreeRTOS synchronization and communication mechanisms.

<div align="center">

### 🔮 HOW EVERYTHING CONNECTS

</div>

<pre>
                         ┌──────────────────────┐
                         │       ESP32          │
                         │    FreeRTOS Kernel   │
                         └──────────┬───────────┘
                                    │
               ┌────────────────────┼────────────────────┐
               │                    │                    │
               ▼                    ▼                    ▼
        ┌─────────────┐      ┌─────────────┐      ┌─────────────┐
        │ SensorTask  │      │  TempTask   │      │ ButtonTask  │
        │ MPU6050     │      │ Temperature │      │ User Input  │
        └──────┬──────┘      └──────┬──────┘      └──────▲──────┘
               │                    │                    │
               │                    │             Binary Semaphore
               │                    │                    ▲
               └──────────┬─────────┘                    │
                          │                         Button ISR
                          ▼
                  ┌───────────────┐
                  │ Sensor Data   │
                  │ Communication │
                  │ Queue         │
                  └───────┬───────┘
                          │
             ┌────────────┼─────────────┐
             │            │             │
             ▼            ▼             ▼
       ┌──────────┐ ┌──────────┐ ┌────────────┐
       │ Report   │ │ Logger   │ │ MQTT       │
       │ Task     │ │ Task     │ │ Task       │
       └────┬─────┘ └────┬─────┘ └─────┬──────┘
            │            │             │
            ▼            ▼             ▼
       Serial Output  LittleFS      Wi-Fi / MQTT
                     CSV Logs        Broker

                   ┌─────────────────┐
                   │ HeartbeatTask   │
                   │ System Activity │
                   └─────────────────┘

                   ┌─────────────────┐
                   │ Watchdog &      │
                   │ Memory Monitor  │
                   └─────────────────┘

       Shared resources are coordinated using mutexes.
       Task communication and event signalling use
       FreeRTOS queues and semaphores.
</pre>

> **Architecture note:** The diagram presents the system's functional relationships. Individual data paths and task implementations are defined by the firmware in the repository.

---

## ⚙️ THE MULTITASKING ENGINE

The ESP32 runs multiple FreeRTOS tasks, allowing independent activities to progress concurrently.

Rather than treating synchronization mechanisms as separate examples, this project uses them together to coordinate the sensor hub.

### 🧩 Task responsibilities

| FreeRTOS Task | Responsibility | Role in the system |
|---|---|---|
| `SensorTask` | Reads motion data from MPU6050 | Acquires sensor measurements |
| `TempTask` | Handles temperature monitoring | Maintains temperature information |
| `ButtonTask` | Processes button events | Responds to user input |
| `ReportTask` | Reports sensor information | Displays readings and system output |
| `LoggerTask` | Writes sensor information to storage | Maintains local CSV logs |
| `MqttTask` | Handles network publishing | Sends sensor information to MQTT |
| `HeartbeatTask` | Indicates system activity | Provides a visual heartbeat |

### 🔄 How the tasks cooperate

The sensor acquisition task reads measurements from the MPU6050 through the I²C interface. Since I²C is a shared resource, access is protected using an I²C mutex.

After acquiring a reading, the sensor task packages the information into a sensor message containing acceleration values, temperature and timing information.

The message is passed through a FreeRTOS queue, allowing receiving tasks to process information without requiring the sensor acquisition task to wait for every operation to finish.

Reporting, logging and network communication form the downstream processing responsibilities of the system.

The serial interface is also a shared resource. A serial mutex prevents multiple tasks from writing to the interface simultaneously and producing mixed or corrupted output.

Meanwhile, button input is handled through an interrupt. The interrupt service routine signals the ButtonTask using a binary semaphore. The task then handles the button event outside the ISR, with debouncing to avoid repeated triggering.

This creates a coordinated system in which:

- **Queues** transfer sensor information between tasks.
- **Mutexes** protect shared resources such as I²C and Serial.
- **Binary semaphores** signal button events from an ISR to a task.
- **Task scheduling** allows periodic and event-driven operations to coexist.

All these mechanisms work together to make the sensor hub responsive and organized.

---

## ⏱️ REAL-TIME TASK SCHEDULING

Periodic tasks use `vTaskDelayUntil()` to maintain consistent execution intervals.

Unlike a simple relative delay, this scheduling approach uses the previous wake-up time as a reference, helping reduce accumulated timing drift.

### 📊 Measured task timing

| Task | Target Period | Average Period | Minimum | Maximum | Jitter |
|---|---:|---:|---:|---:|---:|
| SensorTask | 100 ms | 99,999 µs | 99,940 µs | 100,006 µs | 66 µs |
| HeartbeatTask | 500 ms | 499,994 µs | 499,446 µs | 500,000 µs | 554 µs |
| ReportTask | 1000 ms | 999,999 µs | 999,965 µs | 1,000,000 µs | 35 µs |

**Measurement duration:** Approximately 53 seconds.

### 🔍 Timing observations

- SensorTask maintained an average period very close to its 100 ms target.
- HeartbeatTask maintained its 500 ms periodic interval.
- ReportTask showed a very small measured timing variation.
- The measured jitter values indicate the variation between observed execution intervals.

These measurements demonstrate the periodic scheduling behaviour of the FreeRTOS tasks under the tested conditions.

---

## 📡 SENSOR ACQUISITION & DATA FLOW

The sensor hub uses an MPU6050 to obtain motion measurements.

The acquired sensor information includes:

| Parameter | Description |
|---|---|
| `ax` | X-axis acceleration |
| `ay` | Y-axis acceleration |
| `az` | Z-axis acceleration |
| `temp` | Temperature reading |
| `timestamp` | Time associated with the measurement |
| `seq` | Reading sequence number |

A sensor message is structured so that readings can be transferred and processed consistently.

The data flow connects acquisition, reporting, storage and network communication, allowing the same sensor hub to support both local monitoring and remote observation.

---

## 💾 LOCAL DATA LOGGING — LITTLEFS

The system uses LittleFS to maintain local sensor records.

This provides persistent logging without depending entirely on network availability.

Sensor information is stored in CSV format.

### 📁 Log file

`/log.csv`

### 📋 CSV structure

| Column | Description |
|---|---|
| `epoch` | Epoch timestamp |
| `ms` | Millisecond timing information |
| `seq` | Reading sequence |
| `ax` | X-axis acceleration |
| `ay` | Y-axis acceleration |
| `az` | Z-axis acceleration |
| `temp` | Temperature |

### 🔁 Automatic log rotation

To prevent the active log file from growing indefinitely, the system implements log rotation.

- Active log file: `/log.csv`
- Rotation threshold: 2048 bytes
- Previous log file: `/log_old.csv`

When the active file exceeds the configured threshold, the existing log is rotated and a new active log is maintained.

This allows the system to continue recording sensor information while limiting the size of the active log.

---

## ☁️ MQTT & IoT CONNECTIVITY

The sensor hub extends beyond local monitoring through MQTT communication.

The MQTT task handles publishing sensor information over Wi-Fi to a public MQTT broker.

### 🌐 Network configuration

| Configuration | Value |
|---|---|
| Broker | `broker.hivemq.com` |
| MQTT TCP Port | `1883` |
| MQTTX SSL Port | `8884` |
| MQTT WebSocket Path | `/mqtt` |

### 📬 MQTT topics

**Sensor readings**

` sensorhub/sensorhub_pons2007/readings `

**System status**

` sensorhub/sensorhub_pons2007/status `

### 📦 Example sensor payload

    {
      "seq": 125,
      "ms": 12500,
      "epoch": 0,
      "ax": 0.12,
      "ay": -0.04,
      "az": 9.81,
      "temp": 25.4
    }

*Example payload structure; values are illustrative.*

### 🔌 Connection management

The network communication design includes:

- Wi-Fi reconnection attempts at configured 8-second intervals.
- MQTT reconnection attempts at configured 3-second intervals.
- MQTT Last Will configuration for connection-status reporting.
- An offline reading buffer with a capacity of 60 readings.

When connectivity is unavailable, readings can be retained in the offline buffer for later publishing.

**Important:** The buffer has a finite capacity. When it becomes full, the oldest buffered reading is dropped to make room for new data. Therefore, offline buffering improves resilience but does not guarantee delivery of every reading.

---

## 🛡️ SYSTEM RELIABILITY & HEALTH MONITORING

A real-time embedded system must do more than perform its normal operations. It should also monitor its own execution and respond to abnormal behaviour.

This project incorporates watchdog supervision and memory monitoring.

### 🐕 Watchdog supervision

The watchdog mechanism monitors task execution and helps detect a simulated SensorTask hang.

When the monitored task becomes unresponsive, the recovery mechanism restarts the affected task.

The simulated failure scenario was tested, and watchdog recovery events were recorded.

### 🧠 Memory monitoring

The system monitors:

- FreeRTOS task stack high-water marks.
- Available heap memory.
- Minimum free heap observed during operation.

These measurements help evaluate whether the system has sufficient memory resources during long-running execution.

### 🔬 One-hour soak test

A long-duration test was performed to evaluate the system under continuous operation.

The test ran for **3618 seconds**, approximately one hour.

#### 📊 Recorded results

| Metric | Recorded Result |
|---|---:|
| Test duration | 3618 seconds |
| Sensor readings generated | 3,577 |
| MQTT messages published | 1,056 |
| MQTT readings dropped | 2,461 |
| Readings remaining buffered | 60 |
| Logger drops | 0 |
| MQTT connections | 4 |
| Watchdog recoveries | 7 |
| Log rotations | 65 |
| Minimum free heap | 190,224 bytes |

### 📈 What the results tell us

- The system continued generating sensor readings throughout the test.
- Local logging recorded zero dropped entries.
- MQTT connectivity was re-established multiple times.
- Watchdog recovery events were recorded during simulated or detected task failures.
- Log rotation operated repeatedly during the test.
- The minimum recorded free heap was 190,224 bytes.

**MQTT delivery limitation:** Of the 3,577 generated readings, 1,056 were published, 2,461 were dropped and 60 remained buffered at the end of the test. This demonstrates the importance of buffer capacity and network throughput when designing reliable IoT communication.

---

## 🔬 INTEGRATED SYSTEM BEHAVIOUR

Here is how the different parts work together during normal operation:

| Stage | System activity |
|---|---|
| 01 — Acquisition | SensorTask obtains readings from the MPU6050. |
| 02 — Resource protection | The I²C mutex coordinates access to the shared I²C interface. |
| 03 — Communication | Sensor information is packaged and transferred using FreeRTOS queue-based communication. |
| 04 — Reporting | ReportTask handles sensor reporting and serial output. |
| 05 — Shared output | The Serial mutex prevents simultaneous conflicting writes. |
| 06 — User interaction | A button interrupt signals ButtonTask through a binary semaphore. |
| 07 — Storage | LoggerTask maintains local LittleFS CSV records. |
| 08 — Networking | MqttTask handles broker communication and sensor publishing. |
| 09 — Activity indication | HeartbeatTask provides a visual indication of system activity. |
| 10 — Reliability | Watchdog and memory monitoring help evaluate system health. |

The result is a single multitasking architecture where sensing, synchronization, communication, storage and reliability mechanisms support one another.

---

## 🧰 HARDWARE & SOFTWARE

### 🔌 Hardware

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| MPU6050 | Motion sensing and temperature measurement |
| Push Button | User input and interrupt generation |
| LED | Heartbeat indication |
| USB connection | Power, programming and serial monitoring |

### 💻 Software and technologies

| Technology | Purpose |
|---|---|
| C/C++ | Embedded firmware development |
| ESP32 | Embedded platform |
| FreeRTOS | Multitasking and scheduling |
| I²C | Sensor communication |
| LittleFS | Local file storage |
| MQTT | IoT messaging |
| Wi-Fi | Network connectivity |
| Wokwi | Simulation |
| MQTTX | MQTT message monitoring |
| Git & GitHub | Version control |

---

## 🚀 RUNNING THE PROJECT

### 1. Clone the repository

    git clone https://github.com/ponsankarii09-hue/Multitasking-Sensor-Hub-with-FreeRTOS.git

### 2. Open the project

Open the repository using your supported ESP32 development environment.

Review the firmware source and the project folders before selecting the appropriate firmware entry point.

### 3. Configure the hardware

Connect or configure the ESP32 with the MPU6050, button and LED according to the firmware pin definitions.

### 4. Configure connectivity

Check the Wi-Fi credentials and MQTT configuration before running the network-enabled firmware.

### 5. Build and upload

Compile the firmware, upload it to the ESP32 and open the serial monitor to observe task activity and system output.

### 6. Observe the system

Monitor sensor readings, button events, logging activity, MQTT messages and system health information.

---

## 📂 REPOSITORY STRUCTURE

The repository contains the firmware, supporting project folders and recorded test information.

    Multitasking-Sensor-Hub-with-FreeRTOS/
    │
    ├── README.md
    │
    ├── Week3/
    │
    ├── Week4/
    │
    └── sensor-hub-freertos/
        │
        ├── src/
        ├── logs/
        ├── Week 2/
        ├── timing_log.txt
        └── ...

*The structure above highlights the project folders; refer to the repository for the complete file listing.*

---

## 📊 PROJECT COMPLETION STATUS

| Project requirement | Status |
|---|---|
| FreeRTOS task implementation | ✅ Completed |
| Periodic task scheduling | ✅ Completed |
| Timing and jitter measurements | ✅ Completed |
| Queue-based task communication | ✅ Completed |
| Mutex-based shared resource protection | ✅ Completed |
| Binary semaphore and button interrupt | ✅ Completed |
| Mutex enabled/disabled experiment | ✅ Completed |
| LittleFS data logging | ✅ Completed |
| Automatic log rotation | ✅ Completed |
| MQTT sensor publishing | ✅ Completed |
| Wi-Fi and MQTT reconnection handling | ✅ Completed |
| Offline buffering | ✅ Implemented |
| Watchdog failure detection and recovery | ✅ Tested |
| Stack and heap monitoring | ✅ Implemented |
| Long-duration soak testing | ✅ Completed |

---

## 🌱 POSSIBLE FUTURE IMPROVEMENTS

Although the current implementation demonstrates the required multitasking and IoT functionality, there are opportunities to improve the system further:

- Increase MQTT delivery reliability during extended network outages.
- Introduce configurable offline buffer policies.
- Add more detailed task execution and CPU usage statistics.
- Improve error handling for sensor and storage operations.
- Add a live sensor dashboard for remote visualization.
- Introduce secure MQTT communication and authentication.
- Expand the system to support additional sensors.

---

## 💜 KEY LEARNINGS

Building this project provided practical experience with:

- Real-time task scheduling and execution.
- Concurrent embedded system design.
- Inter-task communication and synchronization.
- Shared resource protection.
- Interrupt-driven task signalling.
- Persistent file storage.
- IoT messaging and connectivity management.
- Watchdog-based fault recovery.
- Memory monitoring and system testing.
- Evaluating reliability through long-duration experiments.

The most important takeaway is that a multitasking embedded system is not simply a collection of independent tasks. Its reliability depends on how those tasks communicate, share resources and respond to failures.

---

<div align="center">

## 🌌 ONE SENSOR HUB. MANY TASKS. ONE COORDINATED SYSTEM.

**Built with ESP32 + FreeRTOS**

<br>

⭐ If you find this project interesting, consider giving the repository a star!

[![GitHub Repository](https://img.shields.io/badge/GitHub-Explore%20Project-181717?style=for-the-badge&logo=github)](https://github.com/ponsankarii09-hue/Multitasking-Sensor-Hub-with-FreeRTOS)

[![Wokwi Simulation](https://img.shields.io/badge/Wokwi-Explore%20Simulation-6A5ACD?style=for-the-badge)](https://wokwi.com/projects/483843474338632705)

<sub>Designed, developed and tested as an ESP32 FreeRTOS multitasking sensor hub.</sub>

</div>
