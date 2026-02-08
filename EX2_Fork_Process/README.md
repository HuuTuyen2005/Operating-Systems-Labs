### EX2: fork 
Viết chương trình tạo ra tổng cộng đúng 5 process, mỗi tiến trình in ra một giá trị 1-5 và không lặp lại.

## How It Works
- The program starts with a single parent process.
- The parent process prints the value **1**.
- A `for` loop is used to call `fork()` exactly four times.
- Each call to `fork()` creates one child process.
- In each child process:
  - A unique number from **2 to 5** is printed.
  - The process terminates immediately using `exit(0)` to prevent further process creation.
- The parent process waits for all child processes to finish using `wait()`, ensuring proper process synchronization and avoiding zombie processes.

---

## Build and Run

Compile the program using `gcc`:
```bash
gcc fork_process.c -o fork_process

```
Run the executable:
```bash
./fork_process
