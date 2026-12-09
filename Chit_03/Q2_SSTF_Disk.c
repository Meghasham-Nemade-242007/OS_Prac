#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, head, i, j, total_seek = 0;
    int req[100], visited[100] = {0};

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    printf("Enter disk request sequence: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\nSeek Sequence: %d", head);

    for (i = 0; i < n; i++) {
        int min_dist = 1000000;
        int idx = -1;

        for (j = 0; j < n; j++) {
            if (!visited[j]) {
                int dist = abs(req[j] - head);
                if (dist < min_dist) {
                    min_dist = dist;
                    idx = j;
                }
            }
        }

        visited[idx] = 1;
        total_seek += min_dist;
        head = req[idx];
        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time (Head Movement): %d\n", total_seek);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_03
gcc Q2_SSTF_Disk.c -o q2
./q2

Sample Input:
Enter number of disk requests: 8
Enter disk request sequence: 98 183 37 122 14 124 65 67
Enter initial head position: 53

Sample Output:
Seek Sequence: 53 -> 65 -> 67 -> 37 -> 14 -> 98 -> 122 -> 124 -> 183
Total Seek Time (Head Movement): 236
*/
