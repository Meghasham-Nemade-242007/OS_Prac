#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/os_prac_fifo"

void run_writer() {
    char msg[256];
    printf("Writer: Enter message to send via FIFO: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\n")] = '\0';

    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd < 0) {
        printf("Writer failed to open FIFO.\n");
        return;
    }
    write(fd, msg, strlen(msg) + 1);
    close(fd);
}

void run_reader() {
    char msg[256];
    int fd = open(FIFO_PATH, O_RDONLY);
    if (fd < 0) {
        printf("Reader failed to open FIFO.\n");
        return;
    }
    read(fd, msg, sizeof(msg));
    close(fd);
    printf("Reader received from FIFO: %s\n", msg);
}

int main(int argc, char *argv[]) {
    if (mkfifo(FIFO_PATH, 0666) == -1 && errno != EEXIST) {
        printf("mkfifo failed.\n");
        return 1;
    }

    if (argc == 2 && strcmp(argv[1], "writer") == 0) {
        run_writer();
        return 0;
    } else if (argc == 2 && strcmp(argv[1], "reader") == 0) {
        run_reader();
        unlink(FIFO_PATH);
        return 0;
    }

    pid_t pid = fork();
    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        run_reader();
    } else {
        run_writer();
        wait(NULL);
        unlink(FIFO_PATH);
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_07
gcc Q1_FIFO_Named_Pipe.c -o q1

Option 1 (Single run using fork):
./q1

Option 2 (Two independent terminals):
Terminal 1: ./q1 reader
Terminal 2: ./q1 writer

Sample Input:
Writer: Enter message to send via FIFO: Hello via Named Pipe

Sample Output:
Reader received from FIFO: Hello via Named Pipe
*/
