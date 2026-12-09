#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        printf("Child process (PID %d) executing 'date' command using execl()...\n", getpid());
        execl("/bin/date", "date", NULL);
        perror("execl failed");
        exit(1);
    } else {
        wait(NULL);
        printf("Parent process (PID %d): Child finished execution.\n", getpid());
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_20
gcc Q1_Fork_Exec.c -o q1
./q1

No user input required.

Sample Output:
Child process (PID 4102) executing 'date' command using execl()...
Tue Dec  8 21:45:00 IST 2026
Parent process (PID 4101): Child finished execution.
*/
