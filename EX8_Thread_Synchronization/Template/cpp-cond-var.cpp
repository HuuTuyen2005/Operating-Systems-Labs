#include <thread>
#include <mutex>
#include <condition_variable>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int x = 0, y = 0;
int xready = 0, yready = 0;

std::mutex mtx;
std::condition_variable cv;

void* thread1(void*) {
    usleep(rand() % 1000000 + 1000000);
    
    x = 10;
    xready = 1;

    mtx.lock();
    cv.notify_one();
    mtx.unlock();

    return NULL;
}

void* thread2(void*) {
    usleep(rand() % 1000000 + 1000000);
    
    y = 20;
    yready = 1;

    mtx.lock();
    cv.notify_one();
    mtx.unlock();
    
    return NULL;
}


int main() {
    srand(time(NULL));
    
    std::thread t1(thread1);
    std::thread t2(thread2);

    std::unique_lock lock(mtx);
    while (!xready || !yready)
        cv.wait(lock);
    lock.unlock();
    
    printf("x + y = %d\n", x+y);

    t1.join();
    t2.join();

    return 0;
}