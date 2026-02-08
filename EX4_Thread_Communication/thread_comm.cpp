#include <iostream>
#include <thread>
#include <atomic>
#include <unistd.h>

using namespace std;

struct SharedData {
    int x, y, z;
    atomic<bool> xyReady{false};
    atomic<bool> zReady{false};
    atomic<bool> printAllowed{false};
};

SharedData shared_data;

void child_thread() {
    while (!shared_data.printAllowed.load()) {
        usleep(1000);
    }

    cout << "Child: Waiting for x and y..." << endl;

    while (!shared_data.xyReady.load()) {
        usleep(1000);
    }

    shared_data.z = shared_data.x + shared_data.y;
    cout << "Child: Computed z = " << shared_data.z << endl;

    shared_data.zReady.store(true);
}

int main() {
    thread t(child_thread);

    cout << "Parent: Enter x = ";
    cin >> shared_data.x;

    cout << "Parent: Enter y = ";
    cin >> shared_data.y;

    shared_data.printAllowed.store(true);

    shared_data.xyReady.store(true);

    cout << "Parent: Waiting for result..." << endl;

    while (!shared_data.zReady.load()) {
        usleep(1000);
    }

    cout << "Parent: Result z = " << shared_data.z << endl;

    t.join();
    return 0;
}
