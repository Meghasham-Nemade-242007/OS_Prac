#include <pthread.h>
#include <stdio.h>

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int shared_var = 0;
int ready = 0;
int count;

void *sender_thread(void *arg) {
    for (int i = 1; i <= count; i++) {
        pthread_mutex_lock(&mtx);
        while (ready != 0) {
            pthread_cond_wait(&cond, &mtx);
        }
        shared_var = i * 5;
        printf("Thread 1 sent value: %d\n", shared_var);
        ready = 1;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

void *receiver_thread(void *arg) {
    for (int i = 1; i <= count; i++) {
        pthread_mutex_lock(&mtx);
        while (ready != 1) {
            pthread_cond_wait(&cond, &mtx);
        }
        printf("Thread 2 received value: %d (doubled = %d)\n", shared_var, shared_var * 2);
        ready = 0;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    printf("Enter number of messages to exchange: ");
    scanf("%d", &count);

    pthread_create(&t1, NULL, sender_thread, NULL);
    pthread_create(&t2, NULL, receiver_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&cond);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_16
gcc Q1_Two_Thread_Shared_Mutex.c -o q1 -lpthread
./q1

Sample Input:
Enter number of messages to exchange: 3

Sample Output:
Thread 1 sent value: 5
Thread 2 received value: 5 (doubled = 10)
Thread 1 sent value: 10
Thread 2 received value: 10 (doubled = 20)
Thread 1 sent value: 15
Thread 2 received value: 15 (doubled = 30)
*/
