#include <stdio.h>
#include <stdlib.h>

void sort_arr(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

int sstf(int req[], int n, int head) {
    int visited[100] = {0}, total = 0, cur = head;
    printf("SSTF Sequence: %d", cur);
    for (int i = 0; i < n; i++) {
        int min_d = 1000000, idx = -1;
        for (int j = 0; j < n; j++) {
            if (!visited[j]) {
                int d = abs(req[j] - cur);
                if (d < min_d) {
                    min_d = d;
                    idx = j;
                }
            }
        }
        visited[idx] = 1;
        total += min_d;
        cur = req[idx];
        printf(" -> %d", cur);
    }
    printf("\nSSTF Total Seek Time: %d\n\n", total);
    return total;
}

int scan_algo(int req[], int n, int head, int disk_size) {
    int arr[100], i, total = 0, cur = head;
    for (i = 0; i < n; i++) arr[i] = req[i];
    sort_arr(arr, n);

    int split = 0;
    while (split < n && arr[split] < head) split++;

    printf("SCAN Sequence: %d", cur);
    for (i = split; i < n; i++) {
        total += abs(arr[i] - cur);
        cur = arr[i];
        printf(" -> %d", cur);
    }
    if (split > 0 && cur != disk_size - 1) {
        total += abs((disk_size - 1) - cur);
        cur = disk_size - 1;
        printf(" -> %d", cur);
    }
    for (i = split - 1; i >= 0; i--) {
        total += abs(arr[i] - cur);
        cur = arr[i];
        printf(" -> %d", cur);
    }
    printf("\nSCAN Total Seek Time: %d\n\n", total);
    return total;
}

int clook_algo(int req[], int n, int head) {
    int arr[100], i, total = 0, cur = head;
    for (i = 0; i < n; i++) arr[i] = req[i];
    sort_arr(arr, n);

    int split = 0;
    while (split < n && arr[split] < head) split++;

    printf("C-LOOK Sequence: %d", cur);
    for (i = split; i < n; i++) {
        total += abs(arr[i] - cur);
        cur = arr[i];
        printf(" -> %d", cur);
    }
    for (i = 0; i < split; i++) {
        total += abs(arr[i] - cur);
        cur = arr[i];
        printf(" -> %d", cur);
    }
    printf("\nC-LOOK Total Seek Time: %d\n\n", total);
    return total;
}

int main() {
    int n, head, disk_size, req[100];

    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    printf("Enter disk request sequence: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter total disk size: ");
    scanf("%d", &disk_size);

    printf("\n");
    int s1 = sstf(req, n, head);
    int s2 = scan_algo(req, n, head, disk_size);
    int s3 = clook_algo(req, n, head);

    printf("--- Comparison Summary ---\n");
    printf("SSTF   : %d\n", s1);
    printf("SCAN   : %d\n", s2);
    printf("C-LOOK : %d\n", s3);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_18
gcc Q2_Disk_Scheduling_Comparison.c -o q2
./q2

Sample Input:
Enter number of disk requests: 8
Enter disk request sequence: 98 183 37 122 14 124 65 67
Enter initial head position: 53
Enter total disk size: 200

Sample Output:
SSTF Sequence: 53 -> 65 -> 67 -> 37 -> 14 -> 98 -> 122 -> 124 -> 183
SSTF Total Seek Time: 236

SCAN Sequence: 53 -> 65 -> 67 -> 98 -> 122 -> 124 -> 183 -> 199 -> 37 -> 14
SCAN Total Seek Time: 331

C-LOOK Sequence: 53 -> 65 -> 67 -> 98 -> 122 -> 124 -> 183 -> 14 -> 37
C-LOOK Total Seek Time: 322

--- Comparison Summary ---
SSTF   : 236
SCAN   : 331
C-LOOK : 322
*/
