#include <pthread.h>
#include <stdio.h>

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
int turn = 0;
int rounds;

void *worker_thread(void *arg) {
    for (int i = 1; i <= rounds; i++) {
        pthread_mutex_lock(&mtx);
        while (turn != 1) {
            pthread_cond_wait(&cond, &mtx);
        }
        printf("Child Thread: Message %d\n", i);
        turn = 0;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mtx);
    }
    return NULL;
}

int main() {
    pthread_t tid;

    printf("Enter number of alternating rounds: ");
    scanf("%d", &rounds);

    pthread_create(&tid, NULL, worker_thread, NULL);

    for (int i = 1; i <= rounds; i++) {
        pthread_mutex_lock(&mtx);
        while (turn != 0) {
            pthread_cond_wait(&cond, &mtx);
        }
        printf("Main Thread: Message %d\n", i);
        turn = 1;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mtx);
    }

    pthread_join(tid, NULL);
    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&cond);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_12
gcc Q1_Pthread_Alternate_Print.c -o q1 -lpthread
./q1

Sample Input:
Enter number of alternating rounds: 3

Sample Output:
Main Thread: Message 1
Child Thread: Message 1
Main Thread: Message 2
Child Thread: Message 2
Main Thread: Message 3
Child Thread: Message 3
*/
