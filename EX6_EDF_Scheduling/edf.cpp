#include <bits/stdc++.h>
using namespace std;

struct Process {
    int id;
    int t;  // execution time
    int d;  // relative deadline
    int p;  // period
};

struct Job {
    int task_id;
    int release;
    int deadline;
    int remaining;
    int executed;
    int start_time;
};

struct EDFCompare {
    bool operator()(const Job* a, const Job* b) {
        return a->deadline > b->deadline;
    }
};

void schedule(Process P[], int n, int T) {
    priority_queue<Job*, vector<Job*>, EDFCompare> pq;
    vector<int> next_release(n, 0);

    cout << "EDF Scheduling Result\n";
    cout << "-----------------------------\n";

    for (int time = 0; time < T; time++) {

        // Release new jobs
        for (int i = 0; i < n; i++) {
            if (time == next_release[i]) {
                Job* job = new Job;
                job->task_id = P[i].id;
                job->release = time;
                job->deadline = time + P[i].d;
                job->remaining = P[i].t;
                job->executed = 0;
                job->start_time = -1;

                pq.push(job);
                next_release[i] += P[i].p;
            }
        }

        if (!pq.empty()) {
            Job* cur = pq.top();
            pq.pop();

            if (cur->start_time == -1)
                cur->start_time = time;

            cur->remaining--;
            cur->executed++;

            if (cur->remaining == 0) {
                int finish_time = time + 1;
                bool miss = finish_time > cur->deadline;

                cout << "Task P" << cur->task_id
                     << " | Start: " << cur->start_time
                     << " | Exec: " << cur->executed
                     << " | Deadline: " << cur->deadline
                     << " | Miss: " << (miss ? "YES" : "NO") << endl;

                delete cur;
            } else {
                pq.push(cur);
            }
        }
    }
}

int main() {
    Process P[] = {
        {1, 10, 40, 50},
        {2, 20, 75, 80},
        {3, 60, 100, 110}
    };

    int n = 3;
    int T = 300;

    schedule(P, n, T);
    return 0;
}
