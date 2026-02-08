#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <fcntl.h>

typedef struct {
    int x;
    int y;
    int z;
    int xyReady;   // parent finished input
    int zReady;    // child finished computing
} SharedData;

int main() {
    const char *shm_name = "/shared_xy";
    int shm_fd;
    SharedData *data;

    // Create shared memory
    shm_fd = shm_open(shm_name, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(SharedData));

    data = mmap(NULL, sizeof(SharedData),
                PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);

    data->xyReady = 0;
    data->zReady = 0;

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    // Child process
    if (pid == 0) {
        while (data->xyReady == 0)
            usleep(100000);

        data->z = data->x + data->y;
        data->zReady = 1;

        munmap(data, sizeof(SharedData));
        exit(0);
    }

    // Parent process
    printf("Enter x: ");
    scanf("%d", &data->x);
    printf("Enter y: ");
    scanf("%d", &data->y);

    data->xyReady = 1;

    while (data->zReady == 0)
        usleep(100000);

    printf("Result z = %d\n", data->z);

    wait(NULL);
    munmap(data, sizeof(SharedData));
    shm_unlink(shm_name);

    return 0;
}
