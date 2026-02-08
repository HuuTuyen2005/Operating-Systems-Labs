# Priority Scheduling with Round Robin Simulation
```text
EX5: Viết chương trình mô phỏng thuật toán scheduling theo độ ưu tiên kết hợp RR (slide 5.27)
- Chương trình gồm 1 hàm cài đặt thuật toán scheduling, với 2 tham số:
+ Mảng thông tin về các tiến trình, mỗi phần tử gồm: PID, burst time, độ ưu tiên
+ Tham số q

- Hàm in ra quá trình thực thi các tiến trình ở mỗi lần switching context, thông tin gồm: thời điểm, PID, thời gian thực thi bao lâu

- Hàm main() gọi hàm trên với dữ liệu ví dụ được nhập sẵn trong chương trình, không được yêu cầu người dùng nhập dữ liệu
```

## Overview

This program simulates a **CPU scheduling algorithm that combines Priority Scheduling and Round Robin (RR)**, as presented in Operating Systems lectures (slide 5.27).

Each process is assigned a priority level and a CPU burst time. The scheduler always selects processes with the highest priority first, and applies the Round Robin algorithm among processes that share the same priority level.

The simulation prints detailed execution logs showing context switches and execution durations of each process.

---

## How it works

Each process is described by the following attributes:
- **PID**: Process identifier
- **Burst time**: Total CPU execution time required
- **Priority**: Smaller value means higher priority
- **Remaining time**: CPU time left during execution

The scheduling algorithm operates as follows:

1. All processes are stored in a fixed order. The process list is **not sorted or reordered** during execution.
2. At each scheduling step, the scheduler determines the **highest priority level** among all unfinished processes.
3. Only processes with this priority level are selected for execution.
4. These selected processes are scheduled using the **Round Robin algorithm** with a fixed time quantum `q`:
   - Each process runs for at most `q` units of time.
   - If its remaining time is less than `q`, it finishes execution.
5. After each context switch, the program prints:
   - The current simulation time
   - The process ID
   - The actual execution time
6. The simulation continues until all processes have completed execution.

This implementation correctly models Priority Scheduling combined with Round Robin by preserving the original ready queue order and applying Round Robin only within the same priority level.

---

## Build and Run

### Requirements
- C++ compiler supporting **C++11** or later (e.g., `g++`)
- Operating system: Linux, Windows (WSL), or macOS

### Build

```bash
g++ -std=c++11 priority_rr.cpp -o priority_rr
```
### Run
```bash
./priority_rr
