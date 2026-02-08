# Page Replacement Algorithm Simulation: Optimal vs LRU
```text
EX11: Mô phỏng và so sánh 2 thuật toán thay thế frame: optimal và LRU (slide 36, 37) 
Số page: 16

Số frame: 4

Sinh ngẫu nhiên chuỗi truy cập với độ dài 1000 rồi thực thi 2 thuật toán yêu cầu và in ra kết quả: số lần thay thế frame.
```
## Overview
This program simulates and compares two page replacement algorithms commonly studied in Operating Systems:

- **Optimal Page Replacement**
- **Least Recently Used (LRU)**

A random page reference string of fixed length is generated, and both algorithms are applied to measure their performance. The comparison focuses on the **number of frame replacements**, which reflects how often a page must be evicted when memory is full.

### Simulation Parameters
- Number of pages: 16 (pages 0–15)
- Number of frames: 4
- Reference string length: 1000 (randomly generated)

---

## How It Works
1. A random page reference string of length 1000 is generated using `rand()`.

2. **Optimal Algorithm**
   - On a page fault with full memory, the page whose next use is farthest in the future (or not used again) is replaced.
   - This algorithm represents the theoretical lower bound on page replacement performance.

3. **LRU Algorithm**
   - On a page fault with full memory, the page that has not been used for the longest time is replaced.
   - Recent access times are tracked to determine the least recently used page.

4. For each algorithm:
   - Page faults are counted.
   - Frame replacements are counted **only when memory is full** and a page must be evicted.

5. The final output reports the total number of page faults and frame replacements for both algorithms.

---

## Build and Run
Compile the program using `gcc`:

```bash
gcc page_replacement.c -o page_replacement
```
Run the executable:
```bash
./page_replacement
