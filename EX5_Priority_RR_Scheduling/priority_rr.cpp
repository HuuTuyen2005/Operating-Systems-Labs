#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Process {
    int pid;
    int burst;
    int priority;
    int remaining;
};

void priorityRR(vector<Process>& processes, int q) {
    int time = 0;
    int finished = 0;
    int n = processes.size();

    for (auto &p : processes)
        p.remaining = p.burst;

    cout << "Process execution log:\n";

    while (finished < n) {
        // Find highest priority among unfinished processes
        int highestPriority = INT_MAX;
        for (auto &p : processes) {
            if (p.remaining > 0 && p.priority < highestPriority) {
                highestPriority = p.priority;
            }
        }

        // Round Robin for that priority level
        for (auto &p : processes) {
            if (p.remaining > 0 && p.priority == highestPriority) {
                int execTime = min(q, p.remaining);

                cout << "Time " << time
                     << " : Process P" << p.pid
                     << " runs for " << execTime << endl;

                time += execTime;
                p.remaining -= execTime;

                if (p.remaining == 0)
                    finished++;
            }
        }
    }

    cout << "\nAll processes finished at time " << time << endl;
}

int main() {
    vector<Process> processes = {
        {1, 10, 2, 10},
        {2, 5,  1, 5},
        {3, 8,  3, 8},
        {4, 6,  2, 6}
    };

    int timeQuantum = 2;

    priorityRR(processes, timeQuantum);

    return 0;
}
