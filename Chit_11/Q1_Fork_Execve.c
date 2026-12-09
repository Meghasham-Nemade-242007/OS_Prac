#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        printf("Child process (PID %d) executing /bin/ls -l using execve()...\n", getpid());
        char *args[] = {"/bin/ls", "-l", NULL};
        execve("/bin/ls", args, environ);
        perror("execve failed");
        exit(1);
    } else {
        wait(NULL);
        printf("Parent process (PID %d): Child execution finished.\n", getpid());
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_11
gcc Q1_Fork_Execve.c -o q1
./q1

No user input required.

Sample Output:
Child process (PID 3102) executing /bin/ls -l using execve()...
total 20
-rwxr-xr-x 1 user user 16504 Dec  8 21:00 q1
-rw-r--r-- 1 user user   512 Dec  8 21:00 Q1_Fork_Execve.c
Parent process (PID 3101): Child execution finished.
*/
