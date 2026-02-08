# Shared Memory Communication Using Peterson's Algorithm
```text
EX7: Tương tự yêu cầu bài trước, nhưng viết các hàm entry_section() và exit_section() theo phương pháp của Peterson và dùng để đồng bộ các tiến trình.

Nhóm 1-8: dùng pthread; nhóm 9-16: dùng C++ thread.
```

## Overview

This program demonstrates inter-process communication between a parent process and a child process using **shared memory**. Synchronization between the two processes is achieved using **Peterson’s algorithm**, which ensures mutual exclusion without relying on semaphores or mutexes.

The parent process reads two integer values from the keyboard and writes them into shared memory. The child process waits until the data is ready, computes the sum, and writes the result back to shared memory. The parent process then reads and prints the result before releasing the shared memory.

---

## How it works

The program first creates a shared memory segment and initializes shared variables and synchronization flags. After that, the parent process creates a child process using `fork()`.

- The **parent process** enters the critical section using Peterson’s algorithm, reads two integers `x` and `y` from the keyboard, stores them in shared memory, sets the flag `xyReady = 1`, and exits the critical section.
- The **child process** continuously checks the shared variable `xyReady`. When `xyReady == 1`, it enters the critical section, computes `z = x + y`, sets `zReady = 1`, and exits the critical section.
- The **parent process** waits until `zReady == 1`, then enters the critical section again, reads and prints the value of `z`, and finally detaches and removes the shared memory segment.

Peterson’s algorithm guarantees mutual exclusion when accessing shared data, preventing race conditions. Busy waiting is used as part of the synchronization mechanism, which is a characteristic feature of Peterson’s algorithm.

---

## Build and Run

### Build

Compile the program using `gcc`:

```bash
gcc shared_memory_peterson.c -o shared_memory_peterson
```
Run the executable:
```bash
./shared_memory_peterson
