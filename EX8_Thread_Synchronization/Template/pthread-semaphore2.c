#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>

int n = 0;
sem_t mtx;

void* thread1(void*) {
    sem_wait(&mtx);
    printf("n = %d\n", n);
    sem_post(&mtx);
    return NULL;
}

int main() {
    sem_init(&mtx, 0, 0);
    
    pthread_attr_t attr;
    pthread_attr_init(&attr);

    pthread_t t;
    pthread_create(&t, &attr, thread1, NULL);

    n = 10;

    sem_post(&mtx);
    sem_destroy(&mtx);

    pthread_join(t, NULL);

    return 0;
}