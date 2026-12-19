\# ⚙️ Multitasking Sensor Hub with FreeRTOS



A real-time firmware for the \*\*ESP32\*\* that runs four concurrent FreeRTOS tasks: sensor reading, LED heartbeat, serial reporting, and interrupt-driven button handling. Each task has its own priority, and each task's real execution period is measured with microsecond timestamps.



\*\*Simulation:\*\* \[Open in Wokwi]https://wokwi.com/projects/483843474338632705



\---



\## ✨ Features



\- 4 FreeRTOS tasks with different priorities

\- Non-blocking timing with `vTaskDelay()` and `vTaskDelayUntil()`, with no `delay()` anywhere

\- Drift-free periodic scheduling with `vTaskDelayUntil()`

\- Per-task period measurement using `micros()` timestamps (last, min, avg, max)

\- MPU6050 accelerometer read over I2C

\- Button handled by an interrupt (ISR), which gives a semaphore to a task

\- Mutex-protected shared data



\---



\## 🔌 Hardware



| Component | ESP32 Pin |

|-----------|-----------|

| MPU6050 VCC | 3V3 |

| MPU6050 GND | GND |

| MPU6050 SDA | GPIO 21 |

| MPU6050 SCL | GPIO 22 |

| Push button (one side) | GPIO 4 (INPUT\_PULLUP) |

| Push button (other side) | GND |

| LED anode (via 220 Ω resistor) | GPIO 2 |

| LED cathode | GND |



\---



\## 🧵 Tasks



| Task | Priority | Period | Delay Method | Responsibility |

|------|:--------:|:------:|--------------|----------------|

| `ButtonTask` | 4 (highest) | Event-driven | Semaphore wait | Handles button press given by the ISR |

| `SensorTask` | 3 | 100 ms | `vTaskDelayUntil` | Reads MPU6050 acceleration (X, Y, Z) |

| `HeartbeatTask` | 2 | 500 ms | `vTaskDelayUntil` | Toggles the LED to show the system is alive |

| `ReportTask` | 1 (lowest) | 1000 ms | `vTaskDelayUntil` | Prints timing statistics and sensor data over Serial |



\*\*Why these priorities?\*\* The button task is highest so user input gets an immediate response. The sensor task comes next because its sampling must stay regular. Reporting is lowest because serial printing is slow and can wait.



\---



\## 📊 Task Diagram



```mermaid

flowchart TD

&#x20;   BTN(\["Push Button<br/>GPIO 4"]) -->|"FALLING edge interrupt"| ISR\["buttonISR()<br/>xSemaphoreGiveFromISR"]

&#x20;   ISR -->|"binary semaphore"| B\["ButtonTask<br/>Priority 4 | event-driven"]

&#x20;   B -->|"prints press count"| U\[/"Serial Monitor<br/>115200 baud"/]



&#x20;   MPU\[("MPU6050<br/>I2C 21/22")] -->|"read accel"| S\["SensorTask<br/>Priority 3 | 100 ms<br/>vTaskDelayUntil"]

&#x20;   S -->|"writes (mutex)"| D\[("Shared Data<br/>accel + timing stats")]



&#x20;   H\["HeartbeatTask<br/>Priority 2 | 500 ms<br/>vTaskDelayUntil"] -->|"toggles"| L(("LED<br/>GPIO 2"))

&#x20;   H -->|"timestamps (mutex)"| D



&#x20;   D -->|"reads (mutex)"| R\["ReportTask<br/>Priority 1 | 1000 ms<br/>vTaskDelayUntil"]

&#x20;   R -->|"CSV timing log"| U

```



\### Priority Timeline



```

Higher priority

&#x20;  ^

&#x20;4 |  ButtonTask     ▮ (only when button pressed)

&#x20;3 |  SensorTask     ▮        ▮        ▮        ▮   every 100 ms

&#x20;2 |  HeartbeatTask  ▮                 ▮            every 500 ms

&#x20;1 |  ReportTask     ▮                              every 1000 ms

&#x20;  +-----------------------------------------------> time

```



\---



\## ⏱️ Timing Measurement Method



Every task calls `micros()` once per cycle. The period is the difference between the current and previous timestamp:



```

period = now\_us - last\_us

```



`ReportTask` prints the last, minimum, average and maximum period of every task once per second.



\*\*Log format (CSV):\*\*

```

time\_ms,task,target\_us,last\_us,min\_us,avg\_us,max\_us

```



\*\*Sample from `logs/timing\_log.txt`:\*\*

```

time\_ms,task,target\_us,last\_us,min\_us,avg\_us,max\_us

1527,Sensor,100000,100000,99940,99993,100004

1527,Heartbeat,500000,500000,499446,499723,500000

1528,Report,1000000,999965,999965,999965,999965

ACCEL,0,0,16384

53527,Sensor,100000,100000,99940,99999,100006

53527,Heartbeat,500000,500000,499446,499994,500000

53528,Report,1000000,1000000,999965,999999,1000000

ACCEL,0,0,16384

```



Full log: \[`logs/timing\_log.txt`](logs/timing\_log.txt)



!\[Serial Monitor Output](logs/serial\_output.png)



\---



\## 📈 Results (about 53 seconds of runtime)



| Task | Target | Avg Period | Min | Max | Jitter (max − min) |

|------|-------:|-----------:|----:|----:|-------------------:|

| Sensor | 100,000 µs | 99,999 µs | 99,940 µs | 100,006 µs | \*\*66 µs\*\* |

| Heartbeat | 500,000 µs | 499,994 µs | 499,446 µs | 500,000 µs | \*\*554 µs\*\* |

| Report | 1,000,000 µs | 999,999 µs | 999,965 µs | 1,000,000 µs | \*\*35 µs\*\* |



\*\*Observations\*\*

\- All three tasks hold their target period to better than 0.01% on average.

\- The worst-case jitter is about 0.1%, which shows that `vTaskDelayUntil()` keeps the schedule steady and prevents drift.

\- The accelerometer reads `0, 0, 16384`, which is 1 g on the Z axis (the sensor lying flat).



\---



\## 🚀 How to Run



1\. Open the \[Wokwi project]https://wokwi.com/projects/483843474338632705

2\. Click the green \*\*Play\*\* button.

3\. Watch the \*\*Serial Monitor\*\* for the timing log.

4\. Click the MPU6050 and change its sliders to see the `ACCEL` values change.

5\. Click the button to see `\[BUTTON] pressed, count=N`.



To run on real hardware, build `src/main.cpp` with the Arduino-ESP32 core (Arduino IDE or PlatformIO) and use the same wiring.



\---



\## 📁 Project Structure



```

sensor-hub-freertos/

├── src/

│   └── main.cpp          # Firmware (4 FreeRTOS tasks)

├── logs/

│   ├── timing\_log.txt    # Captured timing log

│   └── serial\_output.png # Serial monitor screenshot

└── README.md

```



\---



\## 🧠 Key Concepts Demonstrated



\- Preemptive priority-based scheduling

\- Periodic tasks with `vTaskDelayUntil()`

\- ISR-to-task signalling using a binary semaphore

\- Shared-resource protection with a mutex

\- Real-time performance measurement and jitter analysis



\---



\## 🛠️ Tools



ESP32 (Arduino-ESP32 core) · FreeRTOS · Wokwi Simulator · Git and GitHub

