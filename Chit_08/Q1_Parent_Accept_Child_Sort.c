#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int n, i, j, temp;
    int arr[100];

    printf("Parent: Enter number of elements: ");
    scanf("%d", &n);

    printf("Parent: Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        for (i = 0; i < n - 1; i++) {
            for (j = 0; j < n - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
        printf("Child sorted array: ");
        for (i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    } else {
        wait(NULL);
        printf("Parent: Child completed sorting and displaying.\n");
    }

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_08
gcc Q1_Parent_Accept_Child_Sort.c -o q1
./q1

Sample Input:
Parent: Enter number of elements: 5
Parent: Enter 5 integers: 40 10 50 20 30

Sample Output:
Child sorted array: 10 20 30 40 50
Parent: Child completed sorting and displaying.
*/
