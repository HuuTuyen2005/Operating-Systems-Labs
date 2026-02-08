# Deadlock Detection Algorithm
```text
EX9: Viết các hàm sau:

- Nhóm 1-8: int isSafe(...) (slide 26) kiểm tra hệ thống có ở trạng thái an toàn không.
- Nhóm 9-16: int hasDeadlock(...) (slide 34) kiểm tra hệ thống có đang bị deadlock hay không.

Viết chương trình chạy thử hoàn chỉnh sử dụng hàm đã viết và dữ liệu mẫu được nhập sẵn (không yêu cầu người dùng nhập gì).
```

## Overview

This program implements the **Deadlock Detection Algorithm** used in Operating Systems.
It determines whether a system is currently in a deadlock state based on the
available resources, allocated resources, and outstanding requests of processes.

The program uses predefined sample data and does not require any user input.

---

## How It Works

The algorithm uses two auxiliary data structures:

- **Work**: a copy of the Available resource vector, representing currently usable resources.
- **Finish**: an array indicating whether a process can complete.

The steps are as follows:

1. Initialize `Work = Available`.
2. Set `Finish[i] = true` for processes that have no allocated resources; otherwise, set it to `false`.
3. Repeatedly search for a process `i` such that:
   - `Finish[i] == false`
   - `Request[i] <= Work`
4. If such a process is found, simulate its completion by:
   - Adding its allocated resources back to `Work`
   - Marking `Finish[i] = true`
5. Repeat until no further progress can be made.
6. If at least one process remains unfinished, the system is in a deadlock state.

---

## Build and Run

Compile the program using a C compiler:

```bash
gcc deadlock.c -o deadlock
```
Run the executable:
```bash
./deadlock
```