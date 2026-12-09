#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int n, i, j, temp;
    int arr[100];

    printf("Enter number of integers: ");
    scanf("%d", &n);

    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        printf("Child (PID %d) displaying sorted integers: ", getpid());
        for (i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    } else {
        wait(NULL);
        printf("Parent (PID %d): Child process completed.\n", getpid());
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_02
gcc Q1_Fork_Wait_Sort.c -o q1
./q1

Sample Input:
Enter number of integers: 5
Enter 5 integers: 34 12 89 5 23

Sample Output:
Child (PID 1235) displaying sorted integers: 5 12 23 34 89
Parent (PID 1234): Child process completed.
*/
