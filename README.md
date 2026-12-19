
<div align="center">

![header](https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=200&section=header&text=Multitasking%20Sensor%20Hub&fontSize=42&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=Real-time%20firmware%20with%20FreeRTOS%20on%20ESP32&descAlignY=58&descSize=18)

[![Typing SVG](https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&pause=1000&color=00C2FF&center=true&vCenter=true&width=620&lines=4+concurrent+FreeRTOS+tasks;Priority-based+preemptive+scheduling;Microsecond+timing+measurement;Interrupt-to-task+signalling+with+semaphores;Zero+delay()+calls)](https://git.io/typing-svg)

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-Real--Time-2E8B57?style=for-the-badge)
![Arduino](https://img.shields.io/badge/Arduino--ESP32-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Wokwi](https://img.shields.io/badge/Simulated%20on-Wokwi-6C5CE7?style=for-the-badge)

### 🔗 [▶ Run the live simulation on Wokwi]https://wokwi.com/projects/483843474338632705

</div>

---

## 📖 Table of Contents

1. [Overview](#-overview)
2. [Features](#-features)
3. [Hardware and Wiring](#-hardware-and-wiring)
4. [Tasks and Priorities](#-tasks-and-priorities)
5. [Task Diagram](#-task-diagram)
6. [Timing Measurement](#%EF%B8%8F-timing-measurement)
7. [Results](#-results)
8. [How to Run](#-how-to-run)
9. [Project Structure](#-project-structure)
10. [What I Learned](#-what-i-learned)

---

## 🎯 Overview

This project is a **multitasking sensor hub** built on the ESP32 using **FreeRTOS**. Four tasks run at the same time, each with its own priority and period:

| | What happens | How |
|---|---|---|
| 📡 | Reads an MPU6050 accelerometer | `SensorTask`, every 100 ms |
| 💓 | Blinks an LED as a heartbeat | `HeartbeatTask`, every 500 ms |
| 🖥️ | Prints a timing report | `ReportTask`, every 1000 ms |
| 🔘 | Reacts to a button press instantly | Interrupt + semaphore + `ButtonTask` |

Every task measures its **own real period** with `micros()` timestamps, so the timing is proven with data.

---

## ✨ Features

- ✅ 4 FreeRTOS tasks with **4 different priorities**
- ✅ `vTaskDelayUntil()` for drift-free periodic scheduling
- ✅ `vTaskDelay()` for button debounce
- ✅ **No `delay()`** anywhere in the code
- ✅ Per-task timing stats: **last, min, average, max**
- ✅ I2C accelerometer (MPU6050) on GPIO 21/22
- ✅ Button ISR that does only one thing: gives a semaphore
- ✅ Mutex-protected shared data between tasks
- ✅ CSV-formatted timing log, ready for analysis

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

## 🧵 Tasks and Priorities

| Task | Priority | Period | Delay Method | Responsibility |
|------|:--------:|:------:|--------------|----------------|
| 🔘 `ButtonTask` | **4** (highest) | Event-driven | Semaphore wait | Handles the press signalled by the ISR |
| 📡 `SensorTask` | **3** | 100 ms | `vTaskDelayUntil` | Reads MPU6050 X, Y, Z acceleration |
| 💓 `HeartbeatTask` | **2** | 500 ms | `vTaskDelayUntil` | Toggles the LED |
| 🖥️ `ReportTask` | **1** (lowest) | 1000 ms | `vTaskDelayUntil` | Prints timing stats and sensor data |

> **Why this order?**
> User input must feel instant, so the button task is highest.
> Sampling must stay regular, so the sensor comes next.
> Serial printing is slow and can wait, so reporting is lowest.

---

## 📊 Task Diagram

```mermaid
flowchart TD
    BTN(["🔘 Push Button<br/>GPIO 4"]) -->|"FALLING edge"| ISR["buttonISR()<br/>xSemaphoreGiveFromISR"]
    ISR -->|"binary semaphore"| B["ButtonTask<br/>Priority 4 | event-driven"]
    B -->|"press count"| U[/"🖥️ Serial Monitor<br/>115200 baud"/]

    MPU[("📡 MPU6050<br/>I2C 21/22")] -->|"read accel"| S["SensorTask<br/>Priority 3 | 100 ms<br/>vTaskDelayUntil"]
    S -->|"write (mutex)"| D[("🗄️ Shared Data<br/>accel + timing stats")]

    H["HeartbeatTask<br/>Priority 2 | 500 ms<br/>vTaskDelayUntil"] -->|"toggle"| L(("💡 LED<br/>GPIO 2"))
    H -->|"timestamps (mutex)"| D

    D -->|"read (mutex)"| R["ReportTask<br/>Priority 1 | 1000 ms<br/>vTaskDelayUntil"]
    R -->|"CSV timing log"| U

    style B fill:#e74c3c,color:#fff
    style S fill:#e67e22,color:#fff
    style H fill:#f1c40f,color:#000
    style R fill:#2ecc71,color:#fff
```

### Priority Timeline

```
Priority
   4 |  🔘 ButtonTask     ▮ (only when the button is pressed)
   3 |  📡 SensorTask     ▮    ▮    ▮    ▮    ▮    every 100 ms
   2 |  💓 HeartbeatTask  ▮              ▮         every 500 ms
   1 |  🖥️ ReportTask     ▮                        every 1000 ms
     +----------------------------------------------> time
```

---

## ⏱️ Timing Measurement

Every task records `micros()` once per cycle. The period is the difference between two consecutive timestamps:

```
period = now_us - last_us
```

`ReportTask` prints last, min, average and max period for every task each second.

**CSV log format**
```
time_ms,task,target_us,last_us,min_us,avg_us,max_us
```

**Sample from the log**
```
time_ms,task,target_us,last_us,min_us,avg_us,max_us
1527,Sensor,100000,100000,99940,99993,100004
1527,Heartbeat,500000,500000,499446,499723,500000
1528,Report,1000000,999965,999965,999965,999965
ACCEL,0,0,16384
53527,Sensor,100000,100000,99940,99999,100006
53527,Heartbeat,500000,500000,499446,499994,500000
53528,Report,1000000,1000000,999965,999999,1000000
ACCEL,0,0,16384
```

📄 Full log: [`timing_log.txt`](sensor/logs/timing_log.txt)

### Serial Monitor Output

![Serial Monitor Output](sensor/logs/serial_output.png)

---

## 📈 Results

Measured over about **53 seconds** of runtime:

| Task | Target | Average | Min | Max | Jitter (max − min) |
|------|-------:|--------:|----:|----:|-------------------:|
| 📡 Sensor | 100,000 µs | 99,999 µs | 99,940 µs | 100,006 µs | **66 µs** |
| 💓 Heartbeat | 500,000 µs | 499,994 µs | 499,446 µs | 500,000 µs | **554 µs** |
| 🖥️ Report | 1,000,000 µs | 999,999 µs | 999,965 µs | 1,000,000 µs | **35 µs** |

### 🔍 Key Findings

- 🎯 Every task holds its target period to **better than 0.01 %** on average.
- 📉 Worst-case jitter is about **0.1 %**, so `vTaskDelayUntil()` keeps the schedule steady with **no drift**.
- 🧭 The accelerometer reads `0, 0, 16384`, which is **1 g on the Z axis** (the sensor lying flat).
- 🔘 The button interrupt is detected and counted correctly (`[BUTTON] pressed, count=N`).

---

## 🚀 How to Run

1. Open the [Wokwi simulation]https://wokwi.com/projects/483843474338632705
2. Click the green **Play** button.
3. Watch the **Serial Monitor** for the live timing log.
4. Click the **MPU6050** and move its sliders to see the `ACCEL` values change.
5. Click the **green button** to see `[BUTTON] pressed, count=N`.

**On real hardware:** build [`main.cpp`](sensor/src/main.cpp) with the Arduino-ESP32 core (Arduino IDE or PlatformIO) and use the wiring table above.

---

## 📁 Project Structure

```
repository/
├── README.md
└── sensor/
    ├── src/
    │   └── main.cpp            # Firmware with 4 FreeRTOS tasks
    └── logs/
        ├── timing_log.txt      # Captured timing log
        └── serial_output.png   # Serial monitor screenshot
```

---

## 🧠 What I Learned

- 🔹 Preemptive, priority-based scheduling in FreeRTOS
- 🔹 Why `vTaskDelayUntil()` prevents drift compared with `vTaskDelay()`
- 🔹 Keeping an ISR tiny and moving the work into a task
- 🔹 Protecting shared data with a mutex
- 🔹 Measuring jitter and proving real-time behaviour with data

---

<div align="center">

### 🛠️ Built With

ESP32 · FreeRTOS · Arduino-ESP32 · Wokwi · Git and GitHub

![footer](https://capsule-render.vercel.app/api?type=waving&color=0:2c5364,100:0f2027&height=100&section=footer)

</div>
