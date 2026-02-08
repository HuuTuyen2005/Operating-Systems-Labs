#include <thread>
#include <mutex>
#include <stdio.h>
#include <unistd.h>

int n = 0;
std::mutex mtx;

void thread1() {
    for (int i = 0; i < 100; i++) {
        std::unique_lock lock(mtx);
        
        int m = n;
        usleep(1);
        m++;
        n = m;
    }
}

int main() {
    std::thread t[10];
    for (int i = 0; i < 10; i++)
        t[i] = std::thread(thread1);

    for (int i = 0; i < 10; i++)
        t[i].join();

    printf("n = %d\n", n);

    return 0;
}