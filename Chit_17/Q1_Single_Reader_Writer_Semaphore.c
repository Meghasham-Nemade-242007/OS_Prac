#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

sem_t can_write;
sem_t can_read;
int shared_value = 0;
int count;

void *writer_thread(void *arg) {
    for (int i = 1; i <= count; i++) {
        sem_wait(&can_write);
        shared_value = i * 100;
        printf("Writer wrote: %d\n", shared_value);
        sem_post(&can_read);
    }
    return NULL;
}

void *reader_thread(void *arg) {
    for (int i = 1; i <= count; i++) {
        sem_wait(&can_read);
        printf("Reader read: %d\n", shared_value);
        sem_post(&can_write);
    }
    return NULL;
}

int main() {
    pthread_t r, w;

    printf("Enter number of read/write cycles: ");
    scanf("%d", &count);

    sem_init(&can_write, 0, 1);
    sem_init(&can_read, 0, 0);

    pthread_create(&w, NULL, writer_thread, NULL);
    pthread_create(&r, NULL, reader_thread, NULL);

    pthread_join(w, NULL);
    pthread_join(r, NULL);

    sem_destroy(&can_write);
    sem_destroy(&can_read);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_17
gcc Q1_Single_Reader_Writer_Semaphore.c -o q1 -lpthread
./q1

Sample Input:
Enter number of read/write cycles: 4

Sample Output:
Writer wrote: 100
Reader read: 100
Writer wrote: 200
Reader read: 200
Writer wrote: 300
Reader read: 300
Writer wrote: 400
Reader read: 400
*/
