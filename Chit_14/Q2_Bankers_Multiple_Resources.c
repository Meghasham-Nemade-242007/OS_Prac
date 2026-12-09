#include <stdio.h>

int main() {
    int n, m, i, j, k;
    int alloc[10][10], max[10][10], need[10][10], avail[10];
    int finish[10] = {0}, safe_seq[10], count = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resource types: ");
    scanf("%d", &m);

    printf("Enter Allocation Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("Enter Max Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter Available Resources (%d): ", m);
    for (j = 0; j < m; j++) {
        scanf("%d", &avail[j]);
    }

    printf("\nNeed Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    while (count < n) {
        int found = 0;
        for (i = 0; i < n; i++) {
            if (!finish[i]) {
                int can_run = 1;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        can_run = 0;
                        break;
                    }
                }
                if (can_run) {
                    for (k = 0; k < m; k++) {
                        avail[k] += alloc[i][k];
                    }
                    safe_seq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (!found) {
            printf("\nSystem is NOT in a safe state.\n");
            return 0;
        }
    }

    printf("\nSafe Sequence: ");
    for (i = 0; i < n; i++) {
        printf("P%d", safe_seq[i]);
        if (i < n - 1) {
            printf(" -> ");
        }
    }
    printf("\n");

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_14
gcc Q2_Bankers_Multiple_Resources.c -o q2
./q2

Sample Input:
Enter number of processes: 4
Enter number of resource types: 3
Enter Allocation Matrix (4 x 3):
1 0 1
2 1 1
0 0 2
1 1 0
Enter Max Matrix (4 x 3):
2 1 2
4 2 2
1 1 3
2 2 1
Enter Available Resources (3): 1 1 1

Sample Output:
Need Matrix:
1 1 1
2 1 1
1 1 1
1 1 1

Safe Sequence: P0 -> P1 -> P2 -> P3
*/
