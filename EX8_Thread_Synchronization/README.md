# Thread Synchronization Using C++ Condition Variable
```text
Tương tự yêu cầu bài trước, nhưng dùng các thư viện chuẩn.

Nhóm 1-3: dùng pthread mutex;

Nhóm 4-6: dùng pthread condition variable;

Nhóm 7-9: dùng POSIX semaphore;

Nhóm 10-12: dùng C++ mutex;

Nhóm 13-16: dùng C++ condition variable.

Không được dùng thêm các vòng lặp chờ.
```

## Overview

This exercise demonstrates inter-thread synchronization between a parent thread and a child thread using **C++ standard synchronization primitives**.

The program uses **shared memory**, a **mutex**, and a **condition variable** to coordinate execution order between threads without using busy-wait loops. The goal is to ensure that:
- The child thread computes the result only after the parent thread has provided the input.
- The parent thread prints the result only after the child thread has finished computation.

This implementation follows the requirements of the Operating Systems course and belongs to the group using **C++ condition variable** for synchronization.

---

## How it works

This program demonstrates synchronization between a parent thread and a child thread using **C++ mutex and condition variable**, without busy-waiting.

- A shared data structure contains variables `x`, `y`, `z` and two flags `xyReady` and `zReady`.
- The **parent thread**:
  1. Creates the child thread.
  2. Locks the mutex and reads values `x` and `y` from standard input.
  3. Sets `xyReady = true` and notifies the condition variable.
  4. Waits until `zReady == true`.
  5. Prints the result `z` and terminates.

- The **child thread**:
  1. Locks the mutex and waits on the condition variable until `xyReady == true`.
  2. Computes `z = x + y`.
  3. Sets `zReady = true` and notifies the parent thread.
  4. Terminates.

The condition variable ensures correct execution order between threads, while the mutex guarantees mutual exclusion when accessing shared data. No busy-wait loops are used.

---

## Build and Run

Compile the program using a C++ compiler with pthread support:

```bash
g++ -std=c++11 -pthread sync_thread.cpp -o sync_thread
```
Run the executable:
```bash
./sync_thread
