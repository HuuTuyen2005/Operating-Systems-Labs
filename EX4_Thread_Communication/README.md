# Parent–Child Communication Using Threads
```text 
EX4: Thread [thưởng] 
Tương tự yêu cầu bài trước, nhưng dùng pthread hoặc C++ thread thay vì process.

Nhóm 1-8: dùng pthread; nhóm 9-16: dùng C++ thread.
```

## Overview
This program demonstrates communication and synchronization between a parent thread and a child thread using shared data in C++.  
Instead of using inter-process communication (IPC) mechanisms such as shared memory, this implementation leverages the shared address space of threads.

The program is designed for educational purposes in an Operating Systems course to illustrate the difference between process-based and thread-based communication.

---

## How It Works

The program consists of two threads:

### Parent Thread (Main Thread)
1. Creates a child thread.
2. Reads two integers `x` and `y` from standard input.
3. Sets the flag `xyReady` to indicate that the input data is ready.
4. Waits until the child thread finishes computing the result.
5. Prints the computed value `z = x + y`.
6. Terminates after the child thread exits.

### Child Thread
1. Waits until the flag `xyReady` becomes true.
2. Computes the sum `z = x + y`.
3. Sets the flag `zReady` to notify the parent thread that the result is ready.
4. Terminates.

### Synchronization Mechanism
- Shared variables are stored in a global `SharedData` structure.
- Atomic boolean flags (`xyReady`, `zReady`) are used to avoid data races.
- Busy waiting with a short sleep (`usleep`) is used for synchronization to keep the implementation simple and close to operating system concepts.

---

## Build and Run

### Requirements
- C++ compiler supporting C++11 or later (e.g., `g++`)
- POSIX-compatible operating system (Linux recommended)

### Build
Compile the program using the following command:

```bash
g++ -std=c++11 -pthread thread_comm.cpp -o thread_comm
./thread_comm
