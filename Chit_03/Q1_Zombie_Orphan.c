#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t pid1, pid2;

    printf("--- Zombie Process Demonstration ---\n");
    pid1 = fork();
    if (pid1 == 0) {
        printf("Zombie Child (PID %d, PPID %d) exiting immediately.\n", getpid(), getppid());
        exit(0);
    } else if (pid1 > 0) {
        printf("Parent (PID %d) sleeping for 3 seconds (Child %d is Zombie now).\n", getpid(), pid1);
        sleep(3);
        waitpid(pid1, NULL, 0);
        printf("Parent reaped Zombie Child %d.\n", pid1);
    }

    printf("\n--- Orphan Process Demonstration ---\n");
    pid2 = fork();
    if (pid2 == 0) {
        pid_t grand = fork();
        if (grand == 0) {
            printf("Grandchild (PID %d) initial PPID: %d\n", getpid(), getppid());
            sleep(3);
            printf("Grandchild (PID %d) became Orphan, new PPID: %d\n", getpid(), getppid());
            exit(0);
        } else if (grand > 0) {
            printf("Sub-parent (PID %d) exiting before Grandchild (%d).\n", getpid(), grand);
            exit(0);
        }
    } else if (pid2 > 0) {
        waitpid(pid2, NULL, 0);
        sleep(4);
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_03
gcc Q1_Zombie_Orphan.c -o q1
./q1

No user input required.

Sample Output:
--- Zombie Process Demonstration ---
Parent (PID 2001) sleeping for 3 seconds (Child 2002 is Zombie now).
Zombie Child (PID 2002, PPID 2001) exiting immediately.
Parent reaped Zombie Child 2002.

--- Orphan Process Demonstration ---
Sub-parent (PID 2003) exiting before Grandchild (2004).
Grandchild (PID 2004) initial PPID: 2003
Grandchild (PID 2004) became Orphan, new PPID: 1
*/
