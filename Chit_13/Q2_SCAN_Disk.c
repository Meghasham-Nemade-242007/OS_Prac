#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, head, disk_size, i, j, temp, total_seek = 0;
    int req[100];

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    printf("Enter disk request sequence: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter total disk size (number of cylinders): ");
    scanf("%d", &disk_size);

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (req[j] > req[j + 1]) {
                temp = req[j];
                req[j] = req[j + 1];
                req[j + 1] = temp;
            }
        }
    }

    int split = 0;
    while (split < n && req[split] < head) {
        split++;
    }

    printf("\nSeek Sequence: %d", head);
    int cur = head;

    for (i = split; i < n; i++) {
        total_seek += abs(req[i] - cur);
        cur = req[i];
        printf(" -> %d", cur);
    }

    if (split > 0 && cur != disk_size - 1) {
        total_seek += abs((disk_size - 1) - cur);
        cur = disk_size - 1;
        printf(" -> %d", cur);
    }

    for (i = split - 1; i >= 0; i--) {
        total_seek += abs(req[i] - cur);
        cur = req[i];
        printf(" -> %d", cur);
    }

    printf("\nTotal Head Movement: %d\n", total_seek);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_13
gcc Q2_SCAN_Disk.c -o q2
./q2

Sample Input:
Enter number of disk requests: 8
Enter disk request sequence: 98 183 37 122 14 124 65 67
Enter initial head position: 53
Enter total disk size (number of cylinders): 200

Sample Output:
Seek Sequence: 53 -> 65 -> 67 -> 98 -> 122 -> 124 -> 183 -> 199 -> 37 -> 14
Total Head Movement: 331
*/
