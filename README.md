# Automotive RTOS & Vehicle Network Simulator

## Overview

The Automotive RTOS & Vehicle Network Simulator is a modular Embedded C project that simulates the core functionalities of an automotive Real-Time Operating System (RTOS) along with vehicle communication networks such as CAN and LIN.

The project demonstrates task scheduling, synchronization mechanisms, inter-task communication, ECU management, vehicle network communication, sensor monitoring, logging, and system diagnostics in a console-based simulation environment.

---

## Features

### RTOS Core

* Task Creation and Management
* Task States (READY, RUNNING, BLOCKED)
* Execution Count Tracking
* CPU Time Management
* Ready Queue Management
* System Tick Timer

### Scheduling Algorithms

* Round Robin Scheduler
* Priority-Based Scheduler
* Context Switching Simulation

### Synchronization Mechanisms

* Semaphore Implementation
* Mutex Locking
* Priority Inheritance Protocol

### Inter-Task Communication

* Message Queue
* Message Send and Receive Operations

### Automotive Communication Protocols

#### CAN Bus Simulator

* CAN Frame Transmission
* CAN Frame Reception
* CAN Traffic Monitoring
* CAN Statistics Dashboard
* Error Tracking
* Bus Load Monitoring

#### LIN Bus Simulator

* LIN Frame Transmission
* LIN Frame Reception
* LIN Traffic Monitoring
* LIN Statistics Dashboard
* Error Tracking

### ECU Integration

* Radar ECU
* Engine ECU
* Body ECU
* Infotainment ECU
* Brake ECU

### Vehicle Network Management

* Network Health Monitoring
* Error Analysis
* CAN/LIN Status Monitoring

### Sensor Simulator

* Engine Temperature Sensor
* Vehicle Speed Sensor
* Fuel Level Sensor
* Battery Voltage Sensor
* Radar Distance Sensor

### Logger Module

* Event Logging
* Scheduler Activity Logging
* Communication Logging
* Synchronization Event Logging

### System Dashboard

* Task Statistics
* Scheduler Statistics
* System Tick Monitoring
* CAN Statistics
* LIN Statistics
* Message Queue Statistics
* Sensor Data Monitoring
* Overall Network Health

---

## Project Architecture

```text
+--------------------------------------------------+
|           Automotive RTOS Simulator              |
+--------------------------------------------------+
                     |
    +----------------+----------------+
    |                                 |
    v                                 v

RTOS Core                      Vehicle Networks
---------                      ----------------
Task Manager                   CAN Simulator
Ready Queue                    LIN Simulator
Schedulers                     Network Manager
System Tick

    |
    v

Synchronization
---------------
Semaphore
Mutex
Priority Inheritance

    |
    v

Communication
-------------
Message Queue

    |
    v

Monitoring
----------
Sensor Simulator
Logger Module
System Dashboard
```

---

## Directory Structure

```text
Automotive_RTOS_Simulator/
│
├── include/
│   ├── task.h
│   ├── queue.h
│   ├── scheduler.h
│   ├── semaphore.h
│   ├── mutex.h
│   ├── message_queue.h
│   ├── can.h
│   ├── lin.h
│   ├── network_manager.h
│   ├── sensor.h
│   ├── logger.h
│   ├── dashboard.h
│   └── tick.h
│
├── src/
│   ├── main.c
│   ├── task.c
│   ├── queue.c
│   ├── scheduler.c
│   ├── semaphore.c
│   ├── mutex.c
│   ├── message_queue.c
│   ├── can.c
│   ├── lin.c
│   ├── network_manager.c
│   ├── sensor.c
│   ├── logger.c
│   ├── dashboard.c
│   └── tick.c
│
└── README.md
```

---

## Build Instructions

### Linux / WSL

Compile:

```bash
gcc src/*.c -o rtos
```

Run:

```bash
./rtos
```

---

## Sample Menu

```text
1. Create Task
2. Display Tasks
3. Add Task To Ready Queue
4. Display Ready Queue
5. Remove Task From Ready Queue
6. Run Round Robin Scheduler
7. Run Priority Scheduler
8. Acquire Semaphore
9. Release Semaphore
10. Lock Mutex
11. Unlock Mutex
12. Send Message
13. Receive Message
14. Display Messages
15. Send CAN Frame
16. Receive CAN Frame
17. Display CAN Frames
18. CAN Statistics
19. Send LIN Frame
20. Receive LIN Frame
21. Display LIN Frames
22. LIN Statistics
23. Vehicle Network Status
24. Update Sensors
25. Display Sensors
26. Display Logs
27. System Dashboard
28. Exit
```

---

## Technologies Used

* Embedded C
* GCC Compiler
* Linux / WSL
* Git & GitHub
* RTOS Concepts
* Automotive Communication Protocols (CAN/LIN)

---

## Learning Outcomes

This project demonstrates practical understanding of:

* Real-Time Operating Systems
* Task Scheduling
* Synchronization Mechanisms
* Priority Inheritance
* Inter-Task Communication
* Automotive ECU Communication
* CAN Protocol
* LIN Protocol
* Embedded Software Design
* System Monitoring and Diagnostics

---

## Future Enhancements

* CAN Arbitration Simulation
* LIN Master-Slave Scheduling
* Diagnostic Trouble Code (DTC) Simulator
* AUTOSAR-like Software Architecture
* Multi-Core ECU Scheduling
* Web-Based Monitoring Dashboard
* Socket-Based Distributed ECU Simulation

---

## Author

Ashok J

Electrical and Electronics Engineering

Embedded Systems | Automotive Software | RTOS | CAN/LIN Networks
