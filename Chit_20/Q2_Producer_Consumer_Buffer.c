#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int shared_buffer[BUFFER_SIZE];
int in = 0, out = 0, total_items;

sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t buffer_mutex;

void *producer(void *arg) {
    for (int i = 1; i <= total_items; i++) {
        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        shared_buffer[in] = i;
        printf("Producer inserted %d into buffer[%d]\n", shared_buffer[in], in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
        usleep(70000);
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 1; i <= total_items; i++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);

        int val = shared_buffer[out];
        printf("Consumer removed %d from buffer[%d]\n", val, out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
        usleep(110000);
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;

    printf("Enter number of items to produce and consume: ");
    scanf("%d", &total_items);

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    pthread_mutex_init(&buffer_mutex, NULL);

    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_20
gcc Q2_Producer_Consumer_Buffer.c -o q2 -lpthread
./q2

Sample Input:
Enter number of items to produce and consume: 4

Sample Output:
Producer inserted 1 into buffer[0]
Consumer removed 1 from buffer[0]
Producer inserted 2 into buffer[1]
Producer inserted 3 into buffer[2]
Consumer removed 2 from buffer[1]
Producer inserted 4 into buffer[3]
Consumer removed 3 from buffer[2]
Consumer removed 4 from buffer[3]
*/
