#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define SHM_KEY 5678

struct shm_packet {
    volatile int status;
    char message[256];
};

void run_server() {
    int shmid = shmget(SHM_KEY, sizeof(struct shm_packet), IPC_CREAT | 0666);
    if (shmid < 0) {
        printf("Server shmget failed.\n");
        return;
    }
    struct shm_packet *pkt = (struct shm_packet *)shmat(shmid, NULL, 0);
    pkt->status = 0;

    printf("Server: Enter message for client: ");
    fgets(pkt->message, sizeof(pkt->message), stdin);
    pkt->message[strcspn(pkt->message, "\n")] = '\0';
    pkt->status = 1;

    while (pkt->status != 2) {
        usleep(10000);
    }

    printf("Server: Client acknowledged receipt.\n");
    shmdt(pkt);
    shmctl(shmid, IPC_RMID, NULL);
}

void run_client() {
    int shmid = -1;
    while (shmid < 0) {
        shmid = shmget(SHM_KEY, sizeof(struct shm_packet), 0666);
        usleep(10000);
    }
    struct shm_packet *pkt = (struct shm_packet *)shmat(shmid, NULL, 0);

    while (pkt->status != 1) {
        usleep(10000);
    }

    printf("Client received from Server: %s\n", pkt->message);
    pkt->status = 2;
    shmdt(pkt);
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
cd Chit_07
gcc Q2_Shared_Memory_Client_Server.c -o q2

Option 1 (Single run):
./q2

Option 2 (Two independent terminals):
Terminal 1: ./q2 server
Terminal 2: ./q2 client

Sample Input:
Server: Enter message for client: Welcome to OS Lab

Sample Output:
Client received from Server: Welcome to OS Lab
Server: Client acknowledged receipt.
*/
