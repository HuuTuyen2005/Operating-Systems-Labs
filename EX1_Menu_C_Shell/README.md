# C and Shell Script Menu-Based Calculator
```text
EX1: Viết chương trình dòng lệnh bằng C/C++ & shell script 
1. Viết chương trình C in một menu với các lựa chọn do người dùng cung cấp ở tham số dòng lệnh, chờ người dùng nhập lựa chọn, và trả về giá trị người dùng chọn. Các lựa chọn có thứ tự 1, 2, 3...

2. Viết shell script:

- Cho người dùng nhập giá trị 2 biến x, y

- Sử dụng chương trình C đã viết để in ra lựa chọn các phép toán (cộng, trừ, nhân, chia)

- Thực hiện phép toán tương ứng với hai biến x, y, sau đó in ra kết quả. Nếu là phép toán chia, cần kiểm tra điều kiện y khác 0 thì báo lỗi.
```

---

## Overview
This assignment demonstrates basic interaction between a C program and a shell script in a Unix-like operating system.  
The C program displays a menu based on command-line arguments and returns the selected option using the process exit status.  
The shell script reads user input, invokes the C program, and performs the corresponding arithmetic operation.

---

## How It Works
1. The shell script prompts the user to enter two integers `x` and `y`.
2. The shell script executes the C program with arithmetic operation options.
3. The C program:
   - Prints a numbered menu.
   - Waits for the user to select an option.
   - Returns the selected option as the exit code.
4. The shell script retrieves the exit code using `$?`.
5. Based on the returned value, the shell script performs addition, subtraction, multiplication, or division.
6. Division by zero is checked and reported as an error.

---

## Build and Run
```bash
gcc menu.c -o menu
chmod +x calculator.sh
./calculator.sh
