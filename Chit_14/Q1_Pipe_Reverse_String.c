#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int fd[2];
    char str[256];

    if (pipe(fd) == -1) {
        printf("Pipe failed.\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid > 0) {
        close(fd[0]);
        printf("Enter a string: ");
        fgets(str, sizeof(str), stdin);
        str[strcspn(str, "\n")] = '\0';
        write(fd[1], str, strlen(str) + 1);
        close(fd[1]);
        wait(NULL);
    } else {
        close(fd[1]);
        read(fd[0], str, sizeof(str));
        close(fd[0]);

        int len = strlen(str);
        for (int i = 0; i < len / 2; i++) {
            char tmp = str[i];
            str[i] = str[len - 1 - i];
            str[len - 1 - i] = tmp;
        }

        printf("Child reversed string: %s\n", str);
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_14
gcc Q1_Pipe_Reverse_String.c -o q1
./q1

Sample Input:
Enter a string: Practical

Sample Output:
Child reversed string: lacitcarP
*/
