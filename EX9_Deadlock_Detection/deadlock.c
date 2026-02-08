#include <stdio.h>
#include <stdbool.h>

int hasDeadlock(
    int n, int m,
    int Available[m],
    int Allocation[n][m],
    int Request[n][m]
) {
    int Work[m];
    bool Finish[n];
    
    for (int j = 0; j < m; j++)
        Work[j] = Available[j];

    for (int i = 0; i < n; i++) {
        bool all_zero = true;
        for (int j = 0; j < m; j++) {
            if (Allocation[i][j] != 0) {
                all_zero = false;
                break;
            }
        }
        Finish[i] = all_zero;
    }

    bool progress;
    do {
        progress = false;

        for (int i = 0; i < n; i++) {
            if (!Finish[i]) {
                bool can_run = true;

                for (int j = 0; j < m; j++) {
                    if (Request[i][j] > Work[j]) {
                        can_run = false;
                        break;
                    }
                }

                if (can_run) {
                    for (int j = 0; j < m; j++)
                        Work[j] += Allocation[i][j];

                    Finish[i] = true;
                    progress = true;
                }
            }
        }
    } while (progress);

    for (int i = 0; i < n; i++) {
        if (!Finish[i])
            return 1;
    }

    return 0;
}

int main(void) {
    int n = 5;
    int m = 3;

    int Available[3] = {0, 0, 0};

    int Allocation[5][3] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 3},
        {2, 1, 1},
        {0, 0, 2}
    };

    int Request[5][3] = {
        {0, 0, 0},
        {2, 0, 2},
        {0, 0, 0},
        {1, 0, 0},
        {0, 0, 2}
    };

    // Run detection
    if (hasDeadlock(n, m, Available, Allocation, Request)) {
        printf("DEADLOCK DETECTED\n");
    } else {
        printf("NO DEADLOCK\n");
    }

    return 0;
}
