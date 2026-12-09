#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t can_read = PTHREAD_COND_INITIALIZER;
pthread_cond_t can_write = PTHREAD_COND_INITIALIZER;

int active_readers = 0;
int writing = 0;
int shared_resource = 50;

void *reader(void *arg) {
    int id = *(int *)arg;

    pthread_mutex_lock(&mtx);
    while (writing) {
        pthread_cond_wait(&can_read, &mtx);
    }
    active_readers++;
    printf("Reader %d entered (Total active readers: %d), reading value = %d\n",
           id, active_readers, shared_resource);
    pthread_mutex_unlock(&mtx);

    usleep(150000);

    pthread_mutex_lock(&mtx);
    active_readers--;
    printf("Reader %d leaving (Remaining active readers: %d)\n", id, active_readers);
    if (active_readers == 0) {
        pthread_cond_signal(&can_write);
    }
    pthread_mutex_unlock(&mtx);

    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;

    pthread_mutex_lock(&mtx);
    while (writing || active_readers > 0) {
        pthread_cond_wait(&can_write, &mtx);
    }
    writing = 1;
    pthread_mutex_unlock(&mtx);

    shared_resource += 25;
    printf("Writer %d updated shared_resource to %d\n", id, shared_resource);
    usleep(100000);

    pthread_mutex_lock(&mtx);
    writing = 0;
    pthread_cond_broadcast(&can_read);
    pthread_cond_signal(&can_write);
    pthread_mutex_unlock(&mtx);

    return NULL;
}

int main() {
    int nr, nw;
    pthread_t r[10], w[10];
    int r_id[10], w_id[10];

    printf("Enter number of readers and writers (max 10 each): ");
    scanf("%d %d", &nr, &nw);

    for (int i = 0; i < nr; i++) {
        r_id[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &r_id[i]);
    }
    for (int i = 0; i < nw; i++) {
        w_id[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &w_id[i]);
    }

    for (int i = 0; i < nr; i++) pthread_join(r[i], NULL);
    for (int i = 0; i < nw; i++) pthread_join(w[i], NULL);

    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&can_read);
    pthread_cond_destroy(&can_write);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_19
gcc Q2_Reader_Writer_Multiple_Readers.c -o q2 -lpthread
./q2

Sample Input:
Enter number of readers and writers (max 10 each): 3 1

Sample Output:
Reader 1 entered (Total active readers: 1), reading value = 50
Reader 2 entered (Total active readers: 2), reading value = 50
Reader 3 entered (Total active readers: 3), reading value = 50
Reader 1 leaving (Remaining active readers: 2)
Reader 2 leaving (Remaining active readers: 1)
Reader 3 leaving (Remaining active readers: 0)
Writer 1 updated shared_resource to 75
*/
