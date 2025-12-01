#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

pthread_t TD1, TD2;

int main() {
    int ret;

    void *Worker(void *arg);
    void *Worker2(void *arg);

    ret = pthread_create(&TD1, NULL, Worker, NULL);
    ret = pthread_create(&TD2, NULL, Worker2, NULL);

    printf("%d\n", ret);

    void *Worker(void *arg) {
        for (int i = 0; i < 5; i++) {
            printf("Thread %ld: iteration %d\n", (long)arg, i);
            sleep(1);
        }
        return NULL;
    }
    void *Worker1(void *arg) {
        for (int i = 0; i < 5; i++) {
            printf("Thread %ld: iteration %d\n", (long)arg, i);
            sleep(1);
        }
        return NULL;
    }
    
    return 0;
};