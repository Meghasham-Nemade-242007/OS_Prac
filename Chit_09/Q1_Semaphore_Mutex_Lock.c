#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

sem_t mutex_sem;
int shared_counter = 0;
int increments_per_thread;

void *worker(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < increments_per_thread; i++) {
        sem_wait(&mutex_sem);

        int temp = shared_counter;
        printf("Thread %d entered critical section, counter = %d\n", id, temp);
        usleep(50000);
        shared_counter = temp + 1;
        printf("Thread %d exiting critical section, counter = %d\n", id, shared_counter);

        sem_post(&mutex_sem);
        usleep(20000);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

    printf("Enter number of increments per thread: ");
    scanf("%d", &increments_per_thread);

    sem_init(&mutex_sem, 0, 1);

    pthread_create(&t1, NULL, worker, &id1);
    pthread_create(&t2, NULL, worker, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&mutex_sem);
    printf("\nFinal Shared Counter Value: %d\n", shared_counter);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_09
gcc Q1_Semaphore_Mutex_Lock.c -o q1 -lpthread
./q1

Sample Input:
Enter number of increments per thread: 2

Sample Output:
Thread 1 entered critical section, counter = 0
Thread 1 exiting critical section, counter = 1
Thread 2 entered critical section, counter = 1
Thread 2 exiting critical section, counter = 2
Thread 1 entered critical section, counter = 2
Thread 1 exiting critical section, counter = 3
Thread 2 entered critical section, counter = 3
Thread 2 exiting critical section, counter = 4

Final Shared Counter Value: 4
*/
