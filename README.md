<div align="center">

# ESP32 FreeRTOS MULTI-TASKING SENSOR HUB

### Real-Time Embedded IoT Monitoring and Fault Recovery System

![ESP32](https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif)
![FreeRTOS](https://img.shields.io/badge/RTOS-FreeRTOS-green?style=for-the-badge)
![C++](https://img.shields.io/badge/Language-C%2B%2B-orange?style=for-the-badge&logo=cplusplus)
![MQTT](https://img.shields.io/badge/Protocol-MQTT-purple?style=for-the-badge)
![LittleFS](https://img.shields.io/badge/Storage-LittleFS-yellow?style=for-the-badge)

**An integrated ESP32-based real-time sensor monitoring system combining multitasking, synchronization, persistent storage, IoT communication, watchdog recovery, and system health monitoring.**

[GitHub Repository](https://github.com/ponsankarii09-hue/Multitasking-Sensor-Hub-with-FreeRTOS)
&nbsp; | &nbsp;
[Wokwi Simulation](https://wokwi.com/projects/483843474338632705)

</div>

---

## 1. Project Overview

The ESP32 FreeRTOS Multi-Tasking Sensor Hub is an embedded IoT system developed to demonstrate the practical application of Real-Time Operating System (RTOS) concepts.

The system uses an ESP32 microcontroller and an MPU6050 accelerometer and gyroscope sensor to collect motion and temperature data. FreeRTOS manages multiple independent tasks responsible for sensor acquisition, reporting, persistent logging, network communication, and system monitoring.

The architecture separates these responsibilities into concurrent tasks, allowing sensor acquisition to continue while the system handles storage, MQTT communication, and system health monitoring.

The integrated system includes:

- Real-time task scheduling and timing analysis.
- Queue-based inter-task communication.
- Mutex-based shared-resource protection.
- Interrupt handling using binary semaphores.
- Persistent sensor logging using LittleFS.
- Automatic log-file rotation.
- MQTT-based IoT communication.
- Wi-Fi and MQTT reconnection.
- Offline sensor-data buffering.
- Watchdog-based fault detection and task recovery.
- Stack and heap memory monitoring.
- Long-duration system reliability testing.

## 2. Project Objectives

- Implement concurrent tasks using FreeRTOS.
- Understand task priorities and preemptive scheduling.
- Measure task execution periods and scheduling jitter.
- Implement safe communication between tasks.
- Prevent race conditions using mutexes.
- Handle hardware interrupts without performing lengthy operations inside ISRs.
- Store sensor readings in non-volatile flash memory.
- Implement automatic log rotation.
- Publish sensor data through MQTT.
- Handle temporary network disconnections.
- Implement watchdog-based task recovery.
- Monitor task stack usage and system heap availability.
- Evaluate system stability through continuous operation.

---

## 3. Hardware and Technologies

### Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Development Board | Main microcontroller |
| MPU6050 | Accelerometer and gyroscope sensor |
| Push Button | Interrupt-based user input |
| LED | System heartbeat indicator |
| 220 Ω Resistor | LED current limiting |
| USB Cable | Power and programming |

### Software and Technologies

| Technology | Application |
|---|---|
| ESP32 | Embedded hardware platform |
| FreeRTOS | Real-time multitasking |
| Arduino-ESP32 | Firmware development |
| C/C++ | Embedded programming |
| LittleFS | Persistent flash storage |
| MQTT | IoT messaging protocol |
| PubSubClient | MQTT client library |
| HiveMQ | MQTT broker |
| MQTTX | MQTT monitoring |
| Wokwi | ESP32 simulation |
| Git and GitHub | Version control |

---

## 4. Hardware Connections

The MPU6050 communicates with the ESP32 through the I2C interface.

| Component | ESP32 Pin | Description |
|---|---|---|
| MPU6050 VCC | 3.3V | Power |
| MPU6050 GND | GND | Ground |
| MPU6050 SDA | GPIO 21 | I2C Data |
| MPU6050 SCL | GPIO 22 | I2C Clock |
| Push Button | GPIO 4 | Interrupt input |
| Button other terminal | GND | Ground |
| LED Anode | GPIO 2 through 220 Ω | Heartbeat output |
| LED Cathode | GND | Ground |

The push button uses `INPUT_PULLUP` and generates an interrupt on the falling edge.

---

## 5. System Architecture

The system follows a modular, multi-tasking architecture in which independent FreeRTOS tasks handle different responsibilities.

### Functional Architecture

```text
                    ESP32 MICROCONTROLLER
                         FreeRTOS
                            |
          +-----------------+------------------+
          |                                    |
     MPU6050 Sensor                       Button ISR
          |                                    |
     SensorTask                         Binary Semaphore
          |                                    |
     Sensor Queues                         ButtonTask
          |
    +-----+----------------+
    |                      |
 LoggerTask              MqttTask
    |                      |
 LittleFS              Wi-Fi / MQTT
    |                      |
 Flash Storage          MQTT Broker
    |
 Persistent Logs

          +---------------------------+
          |       System Health       |
          |                           |
          | HeartbeatTask             |
          | Watchdog Monitoring       |
          | Task Recovery             |
          | Stack Monitoring          |
          | Heap Monitoring           |
          +---------------------------+
