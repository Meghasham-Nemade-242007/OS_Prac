#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct shm_data {
    volatile int ready;
    char message[256];
};

int main() {
    int shmid = shmget(IPC_PRIVATE, sizeof(struct shm_data), IPC_CREAT | 0666);
    if (shmid < 0) {
        printf("shmget failed.\n");
        return 1;
    }

    struct shm_data *data = (struct shm_data *)shmat(shmid, NULL, 0);
    data->ready = 0;

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid > 0) {
        printf("Writer Process: Enter message to write to shared memory: ");
        fgets(data->message, sizeof(data->message), stdin);
        data->message[strcspn(data->message, "\n")] = '\0';
        data->ready = 1;
        wait(NULL);
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
    } else {
        while (data->ready == 0) {
            usleep(10000);
        }
        printf("Reader Process read from shared memory: %s\n", data->message);
        shmdt(data);
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_05
gcc Q1_Shared_Memory_IPC.c -o q1
./q1

Sample Input:
Writer Process: Enter message to write to shared memory: Hello Shared Memory

Sample Output:
Reader Process read from shared memory: Hello Shared Memory
*/
