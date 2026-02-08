#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

struct SharedData {
    int x = 0;
    int y = 0;
    int z = 0;

    bool xyReady = false;
    bool zReady  = false;

    std::mutex mtx;
    std::condition_variable cv;
};

SharedData data;

void child_thread() {
    std::unique_lock<std::mutex> lock(data.mtx);

    data.cv.wait(lock, [] { return data.xyReady; });

    data.z = data.x + data.y;
    data.zReady = true;

    data.cv.notify_one();
}

int main() {
    std::thread t(child_thread);

    {
        std::lock_guard<std::mutex> lock(data.mtx);
        std::cout << "Enter x: ";
        std::cin >> data.x;
        std::cout << "Enter y: ";
        std::cin >> data.y;

        data.xyReady = true;
    }

    data.cv.notify_one();

    {
        std::unique_lock<std::mutex> lock(data.mtx);
        data.cv.wait(lock, [] { return data.zReady; });
        std::cout << "Addition z = " << data.z << std::endl;
    }

    t.join();
    return 0;
}
