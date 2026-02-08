#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>

int n = 0;
sem_t mtx;

void* thread1(void*) {

    for (int i = 0; i < 100; i++) {
        sem_wait(&mtx);
            int m = n;
            usleep(1);
            m++;
            n = m;
        sem_post(&mtx);
    }

    return NULL;
}

int main() {
    sem_init(&mtx, 0, 1);

    pthread_attr_t attr;
    pthread_attr_init(&attr);

    pthread_t t[10];
    for (int i = 0; i < 10; i++)
        pthread_create(&t[i], &attr, thread1, NULL);

    for (int i = 0; i < 10; i++)
        pthread_join(t[i], NULL);

    printf("n = %d\n", n);

    sem_destroy(&mtx);
    
    return 0;
}