#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

typedef struct {
    int flag[2];
    int turn;
} PetersonLock;

typedef struct {
    int x, y, z;
    int xyReady;
    int zReady;
    PetersonLock lock;
} SharedData;

void entry_section(PetersonLock* l, int i) {
    int j = 1 - i;
    l->flag[i] = 1;
    l->turn = j;
    while (l->flag[j] && l->turn == j);
}

void exit_section(PetersonLock* l, int i) {
    l->flag[i] = 0;
}

int main() {
    int shmid = shmget(IPC_PRIVATE, sizeof(SharedData), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    SharedData* data = (SharedData*)shmat(shmid, NULL, 0);

    data->xyReady = 0;
    data->zReady = 0;
    data->lock.flag[0] = data->lock.flag[1] = 0;
    data->lock.turn = 0;

    pid_t pid = fork();

    if (pid == 0) {
        /* CHILD */
        while (1) {
            entry_section(&data->lock, 1);
            if (data->xyReady == 1) {
                data->z = data->x + data->y;
                data->zReady = 1;
                exit_section(&data->lock, 1);
                break;
            }
            exit_section(&data->lock, 1);
        }
        shmdt(data);
        exit(0);
    } else {
        /* PARENT */
        entry_section(&data->lock, 0);
        printf("Enter x: ");
        scanf("%d", &data->x);
        printf("Enter y: ");
        scanf("%d", &data->y);
        data->xyReady = 1;
        exit_section(&data->lock, 0);

        while (1) {
            entry_section(&data->lock, 0);
            if (data->zReady == 1) {
                printf("Addition z = %d\n", data->z);
                exit_section(&data->lock, 0);
                break;
            }
            exit_section(&data->lock, 0);
        }

        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}
