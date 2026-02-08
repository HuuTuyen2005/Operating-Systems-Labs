# TLB-Based Logical to Physical Address Translation Simulation
```text
EX10: Mô phỏng thuật toán dịch địa chỉ logic sang vật lý có sử dụng TLB (slide 32):

- Địa chỉ logic có 4 bit cho page number
- TLB có kích thước 4 phần tử

Bỏ qua phần offset.
Page table được khởi tạo ngẫu nhiên.
Mô phỏng 1000 lượt truy cập ngẫu nhiên các page và in ra mỗi lần truy cập là hit hay miss.
Thống kê tỉ lệ hit cuối cùng.
```

## Overview

This program simulates the translation of logical addresses to physical
addresses using a **Translation Lookaside Buffer (TLB)**, as presented in
Operating Systems memory management lectures.

The simulation focuses on evaluating TLB performance by measuring the hit
rate during random page accesses. For simplicity, the page offset is ignored,
and only page number translation is considered.

## How It Works

- The logical address uses **4 bits for the page number**, resulting in
  **16 logical pages**.
- The page table is initialized randomly, mapping each page to a unique frame.
- A **TLB with 4 entries** is used to cache recent page-to-frame mappings.
- The TLB replacement policy is **FIFO**.
- The simulation performs **1000 random page accesses**.

For each memory access:
1. The page number is generated randomly.
2. The TLB is searched for the page:
   - If found, the access is counted as a **TLB hit**.
   - If not found, it is a **TLB miss**, and the page table is consulted.
3. On a TLB miss, the corresponding page-frame mapping is inserted into the TLB.
4. The number of hits and misses is recorded.
5. After all accesses, the **TLB hit rate** is calculated and displayed.

## Build and Run

Compile the program using `gcc`:
```bash
gcc tlb_simulation.c -o tlb_simulation
```
Run the simulation:
```bash
./tlb_simulation
```