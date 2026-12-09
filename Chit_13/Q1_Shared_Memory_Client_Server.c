#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define SHM_KEY 4321

struct shm_block {
    volatile int written;
    volatile int read_done;
    char text[256];
};

void run_server() {
    int shmid = shmget(SHM_KEY, sizeof(struct shm_block), IPC_CREAT | 0666);
    if (shmid < 0) {
        printf("shmget failed.\n");
        return;
    }
    struct shm_block *blk = (struct shm_block *)shmat(shmid, NULL, 0);
    blk->written = 0;
    blk->read_done = 0;

    printf("Server: Enter message to write into shared memory: ");
    fgets(blk->text, sizeof(blk->text), stdin);
    blk->text[strcspn(blk->text, "\n")] = '\0';
    blk->written = 1;

    while (blk->read_done == 0) {
        usleep(10000);
    }

    shmdt(blk);
    shmctl(shmid, IPC_RMID, NULL);
}

void run_client() {
    int shmid = -1;
    while (shmid < 0) {
        shmid = shmget(SHM_KEY, sizeof(struct shm_block), 0666);
        usleep(10000);
    }
    struct shm_block *blk = (struct shm_block *)shmat(shmid, NULL, 0);

    while (blk->written == 0) {
        usleep(10000);
    }

    printf("Client read message: %s\n", blk->text);
    blk->read_done = 1;
    shmdt(blk);
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "server") == 0) {
        run_server();
        return 0;
    } else if (argc == 2 && strcmp(argv[1], "client") == 0) {
        run_client();
        return 0;
    }

    pid_t pid = fork();
    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        usleep(50000);
        run_client();
    } else {
        run_server();
        wait(NULL);
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_13
gcc Q1_Shared_Memory_Client_Server.c -o q1
./q1

(Or in two terminals: ./q1 server and ./q1 client)

Sample Input:
Server: Enter message to write into shared memory: System V Shared Memory

Sample Output:
Client read message: System V Shared Memory
*/
