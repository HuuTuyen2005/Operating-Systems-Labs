# 🖥️ Operating Systems – Programming Exercises Collection

This repository contains **11 programming exercises** for the **Operating Systems** course.
The exercises cover fundamental OS concepts such as **process creation, inter-process communication, scheduling algorithms, memory management, synchronization, and deadlock detection**.

All programs are implemented in **C / C++ and Shell Script**, compiled and tested on **Linux / WSL**.

---

## 📁 Repository Structure

```text
.
├── EX1_Menu_C_Shell/
├── EX2_Fork_Process/
├── EX3_Shared_Memory/
├── EX4_Thread_Communication/
├── EX5_Priority_RR_Scheduling/
├── EX6_EDF_Scheduling/
├── EX7_Peterson_Shared_Memory/
├── EX8_Thread_Synchronization/
├── EX9_Deadlock_Detection/
├── EX10_TLB_Simulation/
├── EX11_Page_Replacement/
├── Makefile
└── README.md   (this file)
```

Each exercise folder contains:

* Source code (`.c`, `.cpp`, `.sh`)
* A **detailed README.md** explaining:

  * Overview
  * How it works
  * Build & Run instructions

---

## 🧪 Exercise List Overview

### **EX1 – Menu-Based Calculator (C & Shell Script)**

* C program prints a dynamic menu from command-line arguments.
* Shell script:

  * Reads `x`, `y`
  * Calls the C program
  * Performs arithmetic operations
* Demonstrates:

  * Process exit codes
  * C–Shell interaction

---

### **EX2 – Process Creation with fork()**

* Creates **exactly 5 processes**
* Each process prints a **unique number (1–5)**
* Demonstrates:

  * `fork()`
  * Parent–child process control
  * `wait()`

---

### **EX3 – Shared Memory Communication (POSIX IPC)**

* Parent–child communication using **POSIX shared memory**
* Synchronization via shared flags
* Demonstrates:

  * `shm_open`, `mmap`
  * Busy waiting
  * Basic IPC

---

### **EX4 – Thread Communication (pthread / C++ thread)**

* Same logic as EX3, but using **threads**
* Shared address space instead of IPC
* Demonstrates:

  * Thread creation
  * Shared data synchronization

---

### **EX5 – Priority Scheduling with Round Robin**

* CPU scheduling simulation:

  * Priority-based selection
  * Round Robin within same priority
* Logs:

  * Context switch time
  * PID
  * Execution duration
* Demonstrates:

  * Scheduling policy design
  * CPU simulation

---

### **EX6 – EDF (Earliest Deadline First) Scheduling**

* Real-time scheduling simulation
* Periodic tasks with:

  * Execution time
  * Deadline
  * Period
* Reports:

  * Start time
  * Execution time
  * Deadline miss
* Demonstrates:

  * Preemptive scheduling
  * Real-time constraints

---

### **EX7 – Shared Memory with Peterson’s Algorithm**

* Parent–child communication using shared memory
* Mutual exclusion via **Peterson’s algorithm**
* No mutex or semaphore
* Demonstrates:

  * Software-based synchronization
  * Critical section protection

---

### **EX8 – Thread Synchronization Using Standard Libraries**

* Parent–child thread communication
* Uses:

  * C++ mutex
  * Condition variable
* **No busy waiting allowed**
* Demonstrates:

  * Proper thread synchronization
  * Condition signaling

---

### **EX9 – Deadlock Detection Algorithm**

* Implements OS deadlock detection
* Uses:

  * Available
  * Allocation
  * Request matrices
* Determines:

  * Safe / deadlock state
* Demonstrates:

  * Resource allocation analysis
  * Deadlock theory

---

### **EX10 – TLB Address Translation Simulation**

* Logical → Physical address translation
* Features:

  * Page table
  * FIFO-based TLB
* Simulates:

  * 1000 random page accesses
  * TLB hit/miss rate
* Demonstrates:

  * Memory hierarchy optimization

---

### **EX11 – Page Replacement Algorithms**

* Compares:

  * Optimal
  * LRU
* Parameters:

  * 16 pages
  * 4 frames
  * 1000 references
* Reports:

  * Page faults
  * Frame replacements
* Demonstrates:

  * Memory management strategies

---

## ⚙️ Build & Run (General)

### Requirements

* GCC / G++ (C11 / C++11)
* Linux / macOS / Windows (WSL recommended)

### Build using Makefile (Recommended)

A global Makefile is provided at the root of this repository to simplify
compilation and management of all Operating Systems exercises.

Build all exercises:
```bash
make
```
Build a specific exercise only:
```bash
make ex1
make ex5
make ex9
```
Remove all generated binaries:
```bash
make clean
```

The Makefile automatically:

- Selects the correct compiler (gcc / g++)

- Applies required flags (-std=c11, -std=c++11, -pthread, -lrt)

- Ensures consistent builds across all exercises

### Manual Compilation (Optional)

If needed, individual programs can be compiled manually:
```bash
gcc file.c -o program
```

or

```bash
g++ -std=c++11 file.cpp -o program
```

### Run

```bash
./program
```

> 📌 **Note:**
> Each exercise folder contains its own README with **exact build & run instructions**.

---

## 🎯 Learning Outcomes

After completing these exercises, you will understand:

* Process & thread creation
* Inter-process communication (IPC)
* Scheduling algorithms
* Synchronization techniques
* Deadlock detection
* Memory management (TLB, paging)
* Real-time scheduling concepts

---

## 📚 Course Information

**Course**: Operating Systems
**Languages**: C / C++ / Shell Script
**Platform**: Linux / WSL

---

## Author
Nguyen Huu Tuyen 
