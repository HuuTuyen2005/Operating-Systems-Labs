#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    pid_t pid;
    int i;

    printf("Parent process: print 1 (PID=%d)\n", getpid());

    for (i = 2; i < 6; i++) {
        pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        } 
        else if (pid == 0) {
            printf("Child process: print %d (PID=%d)\n", i, getpid());
            exit(0);
        }
    }

    for (i = 0; i < 4; i++) {
        wait(NULL);
    }

    return 0;
}