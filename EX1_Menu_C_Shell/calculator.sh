#!/bin/bash

read -p "Enter x: " x
read -p "Enter y: " y

./menu "Addition" "Subtraction" "Multiplication" "Division"

choice=$?

echo "Selected operation: $choice"

case $choice in
    1) 
        result=$((x + y))
        echo "Result: $x + $y = $result"
        ;;
    2)
        result=$((x - y))
        echo "Result: $x - $y = $result"
        ;;
    3) 
        result=$((x * y))
        echo "Result: $x * $y = $result"
        ;;
    4) 
        if [ "$y" -eq 0 ]; then 
            echo "Error: Division by zero is not allowed!"
            exit 1
        fi 
        result=$((x / y))
        echo "Result: $x / $y = $result"
        ;;
    *)
        echo "Invalid operation!"
        ;;
esac