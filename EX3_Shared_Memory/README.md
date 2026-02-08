# Shared Memory Communication Using POSIX IPC
```text
EX3: Shared memory
Dùng cơ chế shared memory để giao tiếp giữa 2 tiến trình mẹ, con.

Tiến trình mẹ tạo vùng nhớ chia sẻ, đọc giá trị x, y từ bàn phím, gán xyReady = 1.
Tiến trình con chờ khi nào xyReady == 1 thì gán z = x + y, rồi gán zReady = 1 và kết thúc.
Tiến trình mẹ chờ khi nào zReady == 1 thì in giá trị z rồi đóng vùng nhớ chia sẻ và kết thúc.
```

## Overview

This program demonstrates inter-process communication (IPC) between a parent process and a child process using **POSIX shared memory**.  
The two processes exchange data through a shared memory region and synchronize their execution using shared flags.

The objective of this program is to illustrate how shared memory can be used for efficient data sharing and simple synchronization between related processes in a UNIX-like operating system.

## How it works

- The parent process creates a POSIX shared memory object using `shm_open` and maps it into memory using `mmap`.
- A shared data structure stores input values `x` and `y`, the result `z`, and two synchronization flags:
  - `xyReady`: indicates that the parent has finished reading input data.
  - `zReady`: indicates that the child has finished computing the result.
- After creating the child process using `fork`, the parent reads `x` and `y` from the keyboard and sets `xyReady = 1`.
- The child process waits until `xyReady == 1`, then computes `z = x + y` and sets `zReady = 1`.
- The parent process waits until `zReady == 1`, prints the result, and releases the shared memory.
- Both processes terminate after completing their execution.

Synchronization between processes is implemented using busy waiting on shared memory flags.

## Build and Run

Compile the program using the GNU Compiler Collection (GCC):

```bash
gcc shared_memory.c -o shared_memory
```
Run the executable:
```bash
./shared_memory