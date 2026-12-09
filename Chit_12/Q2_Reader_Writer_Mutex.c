#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t can_read = PTHREAD_COND_INITIALIZER;
pthread_cond_t can_write = PTHREAD_COND_INITIALIZER;

int read_count = 0;
int writing = 0;
int shared_data = 0;

void *reader(void *arg) {
    int id = *(int *)arg;

    pthread_mutex_lock(&mtx);
    while (writing) {
        pthread_cond_wait(&can_read, &mtx);
    }
    read_count++;
    pthread_mutex_unlock(&mtx);

    printf("Reader %d read shared_data = %d (Active readers: %d)\n", id, shared_data, read_count);
    usleep(100000);

    pthread_mutex_lock(&mtx);
    read_count--;
    if (read_count == 0) {
        pthread_cond_signal(&can_write);
    }
    pthread_mutex_unlock(&mtx);

    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;

    pthread_mutex_lock(&mtx);
    while (writing || read_count > 0) {
        pthread_cond_wait(&can_write, &mtx);
    }
    writing = 1;
    pthread_mutex_unlock(&mtx);

    shared_data += 10;
    printf("Writer %d updated shared_data to %d\n", id, shared_data);
    usleep(100000);

    pthread_mutex_lock(&mtx);
    writing = 0;
    pthread_cond_broadcast(&can_read);
    pthread_cond_signal(&can_write);
    pthread_mutex_unlock(&mtx);

    return NULL;
}

int main() {
    int num_readers, num_writers;
    pthread_t r[10], w[10];
    int r_id[10], w_id[10];

    printf("Enter number of readers and writers (max 10 each): ");
    scanf("%d %d", &num_readers, &num_writers);

    for (int i = 0; i < num_writers; i++) {
        w_id[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &w_id[i]);
    }
    for (int i = 0; i < num_readers; i++) {
        r_id[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &r_id[i]);
    }

    for (int i = 0; i < num_writers; i++) {
        pthread_join(w[i], NULL);
    }
    for (int i = 0; i < num_readers; i++) {
        pthread_join(r[i], NULL);
    }

    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&can_read);
    pthread_cond_destroy(&can_write);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_12
gcc Q2_Reader_Writer_Mutex.c -o q2 -lpthread
./q2

Sample Input:
Enter number of readers and writers (max 10 each): 3 2

Sample Output:
Writer 1 updated shared_data to 10
Reader 1 read shared_data = 10 (Active readers: 3)
Reader 2 read shared_data = 10 (Active readers: 3)
Reader 3 read shared_data = 10 (Active readers: 3)
Writer 2 updated shared_data to 20
*/
