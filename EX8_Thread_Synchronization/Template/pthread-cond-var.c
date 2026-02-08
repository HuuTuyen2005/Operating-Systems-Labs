#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int x = 0, y = 0;
int xready = 0, yready = 0;

pthread_mutex_t mtx;
pthread_cond_t cv;

void* thread1(void*) {
    usleep(rand() % 1000000 + 1000000);
    
    x = 10;
    xready = 1;

    pthread_mutex_lock(&mtx);
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&mtx);

    return NULL;
}

void* thread2(void*) {
    usleep(rand() % 1000000 + 1000000);
    
    y = 20;
    yready = 1;

    pthread_mutex_lock(&mtx);
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&mtx);
    
    return NULL;
}


int main() {
    srand(time(NULL));
    
    pthread_mutex_init(&mtx, NULL);
    pthread_cond_init(&cv, NULL);

    pthread_attr_t attr;
    pthread_attr_init(&attr);

    pthread_t t1, t2;
    pthread_create(&t1, &attr, thread1, NULL);
    pthread_create(&t2, &attr, thread2, NULL);

    pthread_mutex_lock(&mtx);
    while (!xready || !yready)
        pthread_cond_wait(&cv, &mtx);
    pthread_mutex_unlock(&mtx);
    
    printf("x + y = %d\n", x+y);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}