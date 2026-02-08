#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PAGES 16
#define REF_LEN 1000
#define FRAMES 4

int optimal(int ref[], int n, int frames, int *replacements) {
    int memory[FRAMES];
    int faults = 0, count = 0;

    for (int i = 0; i < frames; i++) memory[i] = -1;

    for (int i = 0; i < n; i++) {
        int page = ref[i], found = 0;

        // Check hit
        for (int j = 0; j < frames; j++)
            if (memory[j] == page) { found = 1; break; }

        if (!found) {
            faults++;
            if (count < frames) {
                memory[count++] = page;
            } else {
                (*replacements)++;   //----- tăng số lần thay thế
                int farthest = -1, idx = -1;

                for (int j = 0; j < frames; j++) {
                    int k;
                    for (k = i+1; k < n; k++)
                        if (memory[j] == ref[k]) {
                            if (k > farthest) { farthest = k; idx = j; }
                            break;
                        }
                    if (k == n) { idx = j; break; }
                }
                memory[idx] = page;
            }
        }
    }
    return faults;
}


// ================= LRU =================
int lru(int ref[], int n, int frames, int *replacements) {
    int memory[FRAMES], recent[FRAMES];
    int faults = 0, count = 0;

    for (int i = 0; i < frames; i++)
        memory[i] = recent[i] = -1;

    for (int i = 0; i < n; i++) {
        int page = ref[i], found = 0;

        // check hit
        for (int j = 0; j < frames; j++)
            if (memory[j] == page) { found = 1; recent[j] = i; break; }

        if (!found) {
            faults++;
            if (count < frames) {
                memory[count] = page;
                recent[count] = i;
                count++;
            } else {
                (*replacements)++;   //----- tăng số lần thay frame
                int lru = 0;
                for (int j = 1; j < frames; j++)
                    if (recent[j] < recent[lru]) lru = j;

                memory[lru] = page;
                recent[lru] = i;
            }
        }
    }
    return faults;
}


// ================= MAIN =================
int main() {
    int ref[REF_LEN];
    srand(time(NULL));

    for (int i = 0; i < REF_LEN; i++)
        ref[i] = rand() % PAGES;

    int optimal_rep = 0, lru_rep = 0;

    int faults_opt  = optimal(ref, REF_LEN, FRAMES, &optimal_rep);
    int faults_lru  = lru(ref, REF_LEN, FRAMES, &lru_rep);

    printf("Reference length: %d\nFrames: %d\nPages: 0-%d\n\n",
           REF_LEN, FRAMES, PAGES-1);

    printf("[INFO] Optimal faults: %d | Replacements: %d\n", faults_opt, optimal_rep);
    printf("[INFO] LRU faults:     %d | Replacements: %d\n", faults_lru, lru_rep);

    return 0;
}
