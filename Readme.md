# Cache Controller FSM Simulator

## 1. Project Overview
This project is a behavioral simulation of a cache controller using a **Finite State Machine (FSM)**. It demonstrates the coordination between a CPU and Main Memory using **Write-Back** and **Write-Allocate** policies to manage the "Speed Gap."

## 2. Logic Flow (FSM Diagram)

```mermaid
graph TD
    IDLE((IDLE)) -- "CPU Request" --> COMPARE[COMPARE_TAG]
    COMPARE -- "Hit" --> IDLE
    COMPARE -- "Miss & Clean" --> ALLOCATE[ALLOCATE]
    COMPARE -- "Miss & Dirty" --> WB[WRITE_BACK]
    WB -- "Done" --> ALLOCATE
    ALLOCATE -- "Done" --> COMPARE

```
## Features
- **4-State FSM:** Implements IDLE, COMPARE_TAG, WRITE_BACK, and ALLOCATE.
- **Cycle-by-Cycle Simulation:** Mimics the hardware "heartbeat" to show state transitions over time.
- **Interactive Terminal:** Allows users to input Read/Write requests and observe real-time FSM reactions.
- **Latency Modeling:** Simulates Main Memory delay (configurable latency).

## Requirements
- A C++ compiler (G++, Clang, or MSVC).
- Standard C++11 or higher.

## How to Run
1. Compile the source code:
   `g++ -o cache_sim main.cpp`
2. Execute the simulation:
   `./cache_sim`

## 5. Usage Example

To test all states, enter these commands in order:

1. **Read 10** $\rightarrow$ Triggers **ALLOCATE** (Compulsory Miss).
2. **Write 10** $\rightarrow$ Triggers **HIT** (Sets block to **DIRTY**).
3. **Read 20** $\rightarrow$ Triggers **WRITE_BACK** (Save dirty 10) then **ALLOCATE** (Load 20).


---

## Author & Course Information

**Student Name:** Anika Tahsin Rahman  
**Department:** Computer Science and Engineering (CSE)  
**Course:** CSE 4305: Computer Organization and Architecture (COA)  
**Term:** 3rd Semester (Winter 2026)  
**Project:** Behavioral Simulation of an FSM-Based Cache Controller  

> **Note:** This project was developed as a laboratory assignment to demonstrate the practical application of finite state machines in memory hierarchy management.

