<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:141E30,50:243B55,100:00C9A7&height=220&section=header&text=ESP32%20MULTITASKING%20SENSOR%20HUB&fontSize=32&fontColor=ffffff&fontAlignY=38&desc=Real-Time%20Embedded%20Systems%20with%20FreeRTOS&descAlignY=58&descSize=16" width="100%"/>

<br>

# ⚡ ESP32 MULTITASKING SENSOR HUB

### Real-Time Task Management | FreeRTOS | Embedded Systems

<br>

<a href="https://wokwi.com/projects/483843474338632705">
<img src="https://img.shields.io/badge/▶_RUN_LIVE_SIMULATION-00C9A7?style=for-the-badge&logo=wokwi&logoColor=white" />
</a>

<a href="https://wokwi.com/projects/483843474338632705">
<img src="https://img.shields.io/badge/VIEW_WOKWI_PROJECT-243B55?style=for-the-badge&logo=arduino&logoColor=white" />
</a>

<br><br>

<img src="https://img.shields.io/badge/PLATFORM-ESP32-blue?style=flat-square"/>
<img src="https://img.shields.io/badge/RTOS-FreeRTOS-green?style=flat-square"/>
<img src="https://img.shields.io/badge/LANGUAGE-C%2FC%2B%2B-orange?style=flat-square"/>
<img src="https://img.shields.io/badge/SIMULATOR-WOKWI-purple?style=flat-square"/>

<br><br>

**A real-time multitasking system demonstrating concurrent task execution, resource sharing, synchronization, and inter-task communication using ESP32 and FreeRTOS.**

</div>

---

## 📌 01. PROJECT OVERVIEW

The **ESP32 Multitasking Sensor Hub** is an embedded systems project designed to demonstrate the practical implementation of Real-Time Operating System (RTOS) concepts using the ESP32 microcontroller.

The system executes multiple independent tasks simultaneously using FreeRTOS. It collects accelerometer data from an MPU6050 sensor, monitors temperature, detects button interrupts, controls an LED heartbeat, and reports sensor information through the Serial Monitor.

The project also demonstrates how shared hardware resources can be protected using mutexes and how tasks communicate through queues and semaphores.

The main objective is to understand how a real-time embedded system manages multiple operations efficiently without interfering with one another.

---

## 🎯 02. PROJECT OBJECTIVES

- Implement multitasking using FreeRTOS.
- Understand concurrent task execution.
- Implement mutex-based resource protection.
- Demonstrate semaphore-based task synchronization.
- Establish communication between tasks using queues.
- Handle hardware interrupts efficiently.
- Monitor sensor readings in real time.
- Understand race conditions and resource conflicts.

---

## 🛠️ 03. HARDWARE & TECHNOLOGIES

### Hardware Components

| Component | Purpose |
|:---|:---|
| ESP32 Development Board | Main microcontroller |
| MPU6050 Sensor | Accelerometer and temperature readings |
| LED | System heartbeat indication |
| Push Button | External interrupt input |

### Software & Technologies

| Technology | Application |
|:---|:---|
| Embedded C/C++ | Programming language |
| FreeRTOS | Real-time task management |
| Arduino Framework | ESP32 development |
| I2C Protocol | Sensor communication |
| Wokwi | Online hardware simulation |

---

## ⚙️ 04. SYSTEM ARCHITECTURE

The project consists of five independent FreeRTOS tasks working together.

<div align="center">

```text
                 ┌───────────────────────┐
                 │      ESP32 MCU        │
                 │      FreeRTOS         │
                 └───────────┬───────────┘
                             │
          ┌──────────────────┼──────────────────┐
          │                  │                  │
          ▼                  ▼                  ▼
   ┌─────────────┐    ┌─────────────┐    ┌─────────────┐
   │  SENSOR     │    │ TEMPERATURE │    │   BUTTON    │
   │   TASK      │    │    TASK     │    │    TASK     │
   └──────┬──────┘    └──────┬──────┘    └──────┬──────┘
          │                  │                  │
          └──────────────────┘                  │
                   │                            │
                   ▼                            ▼
             ┌───────────┐                ┌───────────┐
             │ SENSOR    │                │ SEMAPHORE │
             │  QUEUE    │                │           │
             └─────┬─────┘                └───────────┘
                   │
                   ▼
             ┌───────────┐
             │  REPORT   │
             │   TASK    │
             └─────┬─────┘
                   │
                   ▼
             ┌───────────┐
             │  SERIAL   │
             │  MONITOR  │
             └───────────┘

             ┌───────────────┐
             │ HEARTBEAT TASK│
             │   LED CONTROL │
             └───────────────┘
