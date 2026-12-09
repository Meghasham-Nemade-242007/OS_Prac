#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

sem_t sem;
int counter = 0;
int iterations;

void wait_sem(sem_t *s) {
    sem_wait(s);
}

void signal_sem(sem_t *s) {
    sem_post(s);
}

void *increment_task(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < iterations; i++) {
        wait_sem(&sem);
        counter++;
        printf("Thread %d incremented counter to %d\n", id, counter);
        signal_sem(&sem);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

    printf("Enter increments per thread: ");
    scanf("%d", &iterations);

    sem_init(&sem, 0, 1);

    pthread_create(&t1, NULL, increment_task, &id1);
    pthread_create(&t2, NULL, increment_task, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&sem);
    printf("Final counter value: %d\n", counter);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_19
gcc Q1_Semaphore_Wait_Signal.c -o q1 -lpthread
./q1

Sample Input:
Enter increments per thread: 3

Sample Output:
Thread 1 incremented counter to 1
Thread 1 incremented counter to 2
Thread 1 incremented counter to 3
Thread 2 incremented counter to 4
Thread 2 incremented counter to 5
Thread 2 incremented counter to 6
Final counter value: 6
*/
