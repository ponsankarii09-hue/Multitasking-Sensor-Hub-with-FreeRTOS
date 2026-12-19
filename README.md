<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:020024,50:090979,100:00D4FF&height=250&section=header&text=ESP32%20SENSOR%20HUB&fontSize=48&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=REAL-TIME%20MULTITASKING%20WITH%20FREERTOS&descAlignY=60&descSize=16" width="100%"/>

# ⚡ ESP32 MULTITASKING SENSOR HUB

### Real-Time Embedded Systems | FreeRTOS | Task Synchronization

<br>

<a href="https://wokwi.com/projects/483843474338632705">
<img src="https://img.shields.io/badge/🚀_RUN_LIVE_SIMULATION-00D4FF?style=for-the-badge&logo=wokwi&logoColor=black"/>
</a>

<a href="https://wokwi.com/projects/483843474338632705">
<img src="https://img.shields.io/badge/VIEW_PROJECT-WOKWI-blue?style=for-the-badge"/>
</a>

<br><br>

<img src="https://img.shields.io/badge/MICROCONTROLLER-ESP32-red?style=flat-square"/>
<img src="https://img.shields.io/badge/RTOS-FREERTOS-green?style=flat-square"/>
<img src="https://img.shields.io/badge/PROGRAMMING-C%2FC%2B%2B-blue?style=flat-square"/>
<img src="https://img.shields.io/badge/SIMULATION-WOKWI-purple?style=flat-square"/>

<br><br>

**A practical implementation of real-time multitasking using ESP32 and FreeRTOS, featuring concurrent task execution, mutex synchronization, binary semaphores, and queue-based communication.**

<br>

</div>

---

# 📌 01 | PROJECT OVERVIEW

The **ESP32 Multitasking Sensor Hub** is an embedded systems project that demonstrates the implementation of a Real-Time Operating System (RTOS) using an ESP32 microcontroller.

The system uses FreeRTOS to execute multiple independent tasks concurrently. It collects accelerometer readings from an MPU6050 sensor, monitors temperature, detects button interrupts, controls an LED heartbeat, and reports sensor information through the Serial Monitor.

To ensure reliable operation, the project implements:

- Mutexes for shared resource protection.
- Binary semaphores for interrupt-driven synchronization.
- Queues for communication between tasks.
- Periodic task scheduling using FreeRTOS.

The project also includes a configurable mutex ON/OFF experiment to demonstrate the importance of synchronization in multitasking systems.

---

# 🎯 02 | PROJECT OBJECTIVES

- Understand real-time operating systems.
- Implement multitasking using FreeRTOS.
- Create and manage multiple independent tasks.
- Understand task priorities and scheduling.
- Implement mutex-based synchronization.
- Use binary semaphores for event handling.
- Implement inter-task communication using queues.
- Understand race conditions and shared resource conflicts.
- Monitor real-time sensor data.

---

# 🛠️ 03 | HARDWARE COMPONENTS

| Component | Function |
|:---|:---|
| ESP32 Development Board | Main processing unit |
| MPU6050 Sensor | Accelerometer and temperature readings |
| LED | System heartbeat indication |
| Push Button | External interrupt input |
| Jumper Wires | Circuit connections |

# 💻 SOFTWARE & TECHNOLOGIES

| Technology | Purpose |
|:---|:---|
| Embedded C/C++ | Programming |
| FreeRTOS | Real-time task management |
| Arduino Framework | ESP32 development |
| I2C | Sensor communication |
| Wokwi | Online hardware simulation |

---

# ⚙️ 04 | SYSTEM ARCHITECTURE

The ESP32 executes five independent FreeRTOS tasks.

<div align="center">

<img src="https://img.shields.io/badge/ESP32-MAIN_CONTROLLER-007ACC?style=for-the-badge"/>

<br><br>

<table>
<tr>
<td align="center"><b>🔘 BUTTON TASK</b><br>Priority 4<br>Interrupt Handling</td>
<td align="center"><b>📡 SENSOR TASK</b><br>Priority 3<br>Accelerometer Data</td>
<td align="center"><b>🌡️ TEMP TASK</b><br>Priority 3<br>Temperature Reading</td>
</tr>
<tr>
<td align="center"><b>💡 HEARTBEAT TASK</b><br>Priority 2<br>LED Control</td>
<td align="center"><b>📊 REPORT TASK</b><br>Priority 1<br>Serial Reporting</td>
<td align="center"><b>🔄 FREERTOS</b><br>Task Scheduling<br>Synchronization</td>
</tr>
</table>

<br>

<img src="https://img.shields.io/badge/COMMUNICATION-QUEUE%20%7C%20SEMAPHORE%20%7C%20MUTEX-success?style=for-the-badge"/>

</div>

---

# 🔄 05 | FREERTOS TASK IMPLEMENTATION

### 1. BUTTON TASK

**Priority: 4 | Stack: 3072 bytes**

- Detects push-button events.
- Receives notifications through a binary semaphore.
- Implements a 50 ms debounce delay.
- Maintains a button press counter.
- Reports button events through the Serial Monitor.

### 2. SENSOR TASK

**Priority: 3 | Stack: 4096 bytes**

- Reads accelerometer data from the MPU6050.
- Collects X-axis, Y-axis, and Z-axis readings.
- Packages sensor readings into a structured message.
- Sends the message to the sensor queue.
- Executes periodically every 100 ms.

### 3. TEMPERATURE TASK

**Priority: 3 | Stack: 3072 bytes**

- Reads temperature data from the MPU6050.
- Converts raw sensor values into Celsius.
- Updates the shared temperature variable.
- Executes periodically every 100 ms.

### 4. HEARTBEAT TASK

**Priority: 2 | Stack: 3072 bytes**

- Controls the LED connected to GPIO 2.
- Toggles the LED to indicate system activity.
- Reports heartbeat information through the Serial Monitor.
- Executes periodically every 500 ms.

### 5. REPORT TASK

**Priority: 1 | Stack: 4096 bytes**

- Receives sensor messages from the FreeRTOS queue.
- Displays accelerometer readings.
- Displays temperature information.
- Prints timestamped sensor information through the Serial Monitor.

---

# 🔐 06 | SYNCHRONIZATION MECHANISMS

The project demonstrates three important FreeRTOS synchronization and communication mechanisms.

## 🔒 A. MUTEX

Two mutexes are implemented in the project.

**1. I2C Mutex**
- Protects the I2C communication bus.
- Prevents simultaneous conflicting sensor access.

**2. Serial Mutex**
- Protects Serial Monitor output.
- Prevents multiple tasks from mixing their output.

## ⚡ B. BINARY SEMAPHORE

A binary semaphore is used for button interrupt handling.

Working process:

1. The push button generates an interrupt.
2. The interrupt service routine gives the binary semaphore.
3. The Button Task receives the semaphore.
4. The task performs debouncing.
5. The button counter is incremented.
6. The event is printed in the Serial Monitor.

## 📬 C. QUEUE

A FreeRTOS queue transfers sensor information from the Sensor Task to the Report Task.

**Queue configuration:**
- Queue capacity: 10 messages.
- Message type: `SensorMsg`.
- Communication: Sensor Task → Report Task.

If the queue is full, the project increments the dropped-message counter.

---

# 🧪 07 | MUTEX ON/OFF EXPERIMENT

One of the most important features of this project is the ability to compare synchronized and unsynchronized resource access.

The source code contains the following configuration:

<pre><code>#define USE_MUTEX 1</code></pre>

## 🟢 MUTEX ENABLED

<pre><code>#define USE_MUTEX 1</code></pre>

When enabled:

- Mutex protection is active.
- I2C access is protected.
- Serial output is synchronized.
- Shared resources are accessed in a controlled manner.

## 🔴 MUTEX DISABLED

<pre><code>#define USE_MUTEX 0</code></pre>

When disabled:

- Mutex protection is bypassed.
- Tasks can attempt to access shared resources without mutex synchronization.
- Conflicting operations can demonstrate the risks of race conditions.

**This experiment illustrates why synchronization is essential in real-time embedded systems.**

---

# 📊 08 | TASK CONFIGURATION

| Task | Priority | Stack Size | Execution |
|:---|:---:|:---:|:---|
| Button Task | 4 | 3072 | Event-driven |
| Sensor Task | 3 | 4096 | 100 ms |
| Temperature Task | 3 | 3072 | 100 ms |
| Heartbeat Task | 2 | 3072 | 500 ms |
| Report Task | 1 | 4096 | Queue-driven |

### Additional Configuration

| Parameter | Value |
|:---|:---|
| Microcontroller | ESP32 |
| Serial Baud Rate | 115200 |
| I2C Address | 0x68 |
| LED GPIO | 2 |
| Button GPIO | 4 |
| Queue Length | 10 |
| Sensor Interface | I2C |

---

# 📟 09 | SERIAL MONITOR OUTPUT

The Serial Monitor displays real-time information generated by the different tasks.

### Example Output

<pre><code>=== MUTEX ON ===

[HEARTBEAT] value=1
[REPORT] t=100 ax=... ay=... az=... temp=...
[REPORT] t=200 ax=... ay=... az=... temp=...
[BUTTON] value=1
[HEARTBEAT] value=2
[REPORT] t=300 ax=... ay=... az=... temp=...
[REPORT] t=400 ax=... ay=... az=... temp=...
</code></pre>

*Note: The actual sensor readings and timestamps depend on the simulation.*

---

# ▶️ 10 | RUN THE LIVE SIMULATION

<div align="center">

## EXPERIENCE THE PROJECT IN ACTION

Explore the complete ESP32 implementation directly in the Wokwi simulator.

<br>

<a href="https://wokwi.com/projects/483843474338632705">
<img src="https://img.shields.io/badge/🚀_LAUNCH_WOKWI_SIMULATION-00D4FF?style=for-the-badge&logo=wokwi&logoColor=black"/>
</a>

<br><br>

### 🔗 DIRECT PROJECT LINK

<a href="https://wokwi.com/projects/483843474338632705">
https://wokwi.com/projects/483843474338632705
</a>

</div>

### Steps to Run

1. Open the Wokwi project using the link above.
2. Start the simulation.
3. Open the Serial Monitor.
4. Observe the sensor readings and heartbeat messages.
5. Press the push button to generate an interrupt event.
6. Observe the button counter.
7. Change `USE_MUTEX` from `1` to `0` to experiment with mutex protection disabled.
8. Restart the simulation to observe the difference.

---

# 🌍 11 | REAL-WORLD APPLICATIONS

The concepts demonstrated in this project are applicable to:

- Industrial automation systems.
- Real-time monitoring systems.
- IoT-based sensor networks.
- Smart home applications.
- Robotics and embedded control.
- Multi-sensor data acquisition.
- Real-time event monitoring.

---

# 🧠 12 | KEY LEARNINGS

Through this project, the following concepts are explored:

- FreeRTOS task creation and scheduling.
- Task priorities and periodic execution.
- Inter-task communication.
- Mutex-based resource protection.
- Binary semaphore synchronization.
- Interrupt service routines.
- I2C communication.
- Shared resource management.
- Race conditions.
- Real-time sensor monitoring.

---

# 🏆 13 | PROJECT CONCLUSION

The ESP32 Multitasking Sensor Hub demonstrates the practical implementation of real-time multitasking using FreeRTOS.

By integrating sensor acquisition, temperature monitoring, interrupt handling, LED control, and serial reporting, the project illustrates how multiple independent tasks can operate within a single embedded system.

The implementation of mutexes, binary semaphores, and queues demonstrates the importance of synchronization and communication in real-time applications.

The mutex ON/OFF experiment further highlights the importance of protecting shared resources and preventing conflicting operations.

**This project provides practical experience in RTOS concepts and forms a foundation for developing advanced real-time embedded and IoT applications.**

---

<div align="center">

# ⚡ BUILT WITH ESP32 & FREERTOS

### MULTITASKING • SYNCHRONIZATION • REAL-TIME PROCESSING

<br>

<a href="https://wokwi.com/projects/483843474338632705">
<img src="https://img.shields.io/badge/EXPLORE_THE_LIVE_PROJECT-00D4FF?style=for-the-badge&logo=wokwi&logoColor=black"/>
</a>

<br><br>

**THANK YOU FOR VISITING!**

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:020024,50:090979,100:00D4FF&height=150&section=footer" width="100%"/>

</div>
