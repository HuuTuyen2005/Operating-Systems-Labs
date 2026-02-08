#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int n = 0;
pthread_mutex_t mtx;

void* thread1(void*) {

    for (int i = 0; i < 100; i++) {
        pthread_mutex_lock(&mtx);
            int m = n;
            usleep(1);
            m++;
            n = m;
        pthread_mutex_unlock(&mtx);
    }

    return NULL;
}

int main() {
    pthread_mutex_init(&mtx, NULL);

    pthread_attr_t attr;
    pthread_attr_init(&attr);

    pthread_t t[10];
    for (int i = 0; i < 10; i++)
        pthread_create(&t[i], &attr, thread1, NULL);

    for (int i = 0; i < 10; i++)
        pthread_join(t[i], NULL);

    printf("n = %d\n", n);

    return 0;
}