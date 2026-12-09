#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int fd[2];
    char buffer[256];

    if (pipe(fd) == -1) {
        printf("Pipe creation failed.\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid > 0) {
        close(fd[0]);
        printf("Enter a string: ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        write(fd[1], buffer, strlen(buffer) + 1);
        close(fd[1]);
        wait(NULL);
    } else {
        close(fd[1]);
        read(fd[0], buffer, sizeof(buffer));
        close(fd[0]);

        int vowels = 0;
        for (int i = 0; buffer[i] != '\0'; i++) {
            char ch = tolower((unsigned char)buffer[i]);
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                vowels++;
            }
        }

        printf("Child received string: %s\n", buffer);
        printf("Vowel count: %d\n", vowels);
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_04
gcc Q1_Pipe_Vowel_Count.c -o q1
./q1

Sample Input:
Enter a string: Operating Systems

Sample Output:
Child received string: Operating Systems
Vowel count: 6
*/
