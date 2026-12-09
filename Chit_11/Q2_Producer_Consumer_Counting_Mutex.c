#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0, items_count;

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

void *producer(void *arg) {
    for (int i = 1; i <= items_count; i++) {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        buffer[in] = i;
        printf("Produced item %d at slot %d\n", buffer[in], in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        usleep(80000);
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 1; i <= items_count; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int item = buffer[out];
        printf("Consumed item %d from slot %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        usleep(120000);
    }
    return NULL;
}

int main() {
    pthread_t p, c;

    printf("Enter number of items to produce/consume: ");
    scanf("%d", &items_count);

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_11
gcc Q2_Producer_Consumer_Counting_Mutex.c -o q2 -lpthread
./q2

Sample Input:
Enter number of items to produce/consume: 5

Sample Output:
Produced item 1 at slot 0
Consumed item 1 from slot 0
Produced item 2 at slot 1
Produced item 3 at slot 2
Consumed item 2 from slot 1
Produced item 4 at slot 3
Consumed item 3 from slot 2
Produced item 5 at slot 4
Consumed item 4 from slot 3
Consumed item 5 from slot 4
*/
