### EX6: Viết chương trình mô phỏng thuật toán scheduling EDF (slide 5.53) \
```text
EX6: Viết chương trình mô phỏng thuật toán scheduling EDF (slide 5.53)
- Viết hàm: void schedule(Process P[], int n, int T);

- Dữ liệu mẫu (t, d, p):
+ P1: 10, 40, 50
+ P2: 20, 75, 80
+ P3: 60, 100, 110
+ T = 300

In ra: Mỗi tiến trình chạy với thời gian bắt đầu, chạy bao lâu, có miss deadline không.

Hàm main() gọi hàm đã viết với dữ liệu ví dụ được nhập sẵn trong chương trình, không được yêu cầu người dùng nhập dữ liệu.
```

# EDF Scheduling Simulation

## Overview

This project implements a simulation of the **Earliest Deadline First (EDF)** scheduling algorithm, which is commonly used in real-time operating systems.  
The program schedules a set of periodic real-time processes over a fixed simulation interval and reports whether each job meets its deadline.

The implementation follows the requirements of the Operating Systems course assignment and uses predefined input data without requiring user interaction.

---

## How It Works

Each process is characterized by:
- Execution time \( t \)
- Relative deadline \( d \)
- Period \( p \)

During the simulation, each process periodically releases jobs at multiples of its period.  
Each job has:
- A release time
- An absolute deadline equal to `release_time + d`
- A remaining execution time initialized to \( t \)

The scheduler operates in discrete time units from time 0 to \( T \).  
At each time unit:
1. Newly released jobs are inserted into a priority queue.
2. The job with the earliest absolute deadline is selected for execution.
3. Preemption is allowed if a job with an earlier deadline becomes available.
4. When a job finishes, its completion time is compared with its deadline to determine whether a deadline miss occurs.

For each completed job, the program prints:
- Start time
- Total execution time
- Deadline
- Deadline miss status

---

## Build and Run

### Requirements
- C++ compiler supporting C++11 or later
- Standard C++ library

Compile the source file using the following command:

```bash
g++ -std=c++11 edf.cpp -o edf
```
Run the executable:
```bash
./edf
