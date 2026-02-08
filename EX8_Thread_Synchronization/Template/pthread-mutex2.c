#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int n = 0;
pthread_mutex_t mtx;

void* thread1(void*) {
    pthread_mutex_lock(&mtx);
    printf("n = %d\n", n);
    pthread_mutex_unlock(&mtx);
    return NULL;
}

int main() {
    pthread_mutex_init(&mtx, NULL);
    pthread_mutex_lock(&mtx);

    pthread_attr_t attr;
    pthread_attr_init(&attr);

    pthread_t t;
    pthread_create(&t, &attr, thread1, NULL);

    n = 10;

    pthread_mutex_unlock(&mtx);

    pthread_join(t, NULL);

    return 0;
}