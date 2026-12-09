#include <stdio.h>

int fcfs(int pages[], int n, int f) {
    int frames[20], i, j, ptr = 0, faults = 0;
    for (i = 0; i < f; i++) frames[i] = -1;

    for (i = 0; i < n; i++) {
        int found = 0;
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            frames[ptr] = pages[i];
            ptr = (ptr + 1) % f;
            faults++;
        }
    }
    return faults;
}

int lru(int pages[], int n, int f) {
    int frames[20], last[20], i, j, faults = 0, time = 0;
    for (i = 0; i < f; i++) {
        frames[i] = -1;
        last[i] = 0;
    }

    for (i = 0; i < n; i++) {
        int found = 0;
        time++;
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                last[j] = time;
                break;
            }
        }
        if (!found) {
            int pos = -1;
            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }
            }
            if (pos == -1) {
                pos = 0;
                for (j = 1; j < f; j++) {
                    if (last[j] < last[pos]) pos = j;
                }
            }
            frames[pos] = pages[i];
            last[pos] = time;
            faults++;
        }
    }
    return faults;
}

int optimal(int pages[], int n, int f) {
    int frames[20], i, j, k, faults = 0;
    for (i = 0; i < f; i++) frames[i] = -1;

    for (i = 0; i < n; i++) {
        int found = 0;
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            int pos = -1;
            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }
            }
            if (pos == -1) {
                int farthest = -1;
                pos = 0;
                for (j = 0; j < f; j++) {
                    int next_use = n + 1;
                    for (k = i + 1; k < n; k++) {
                        if (frames[j] == pages[k]) {
                            next_use = k;
                            break;
                        }
                    }
                    if (next_use > farthest) {
                        farthest = next_use;
                        pos = j;
                    }
                }
            }
            frames[pos] = pages[i];
            faults++;
        }
    }
    return faults;
}

int main() {
    int f, n, i, pages[100];

    printf("Enter number of frames: ");
    scanf("%d", &f);
    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter page reference string: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    int fcfs_faults = fcfs(pages, n, f);
    int lru_faults = lru(pages, n, f);
    int opt_faults = optimal(pages, n, f);

    printf("\n--- Page Replacement Comparison ---\n");
    printf("Algorithm\tPage Faults\tPage Hits\n");
    printf("FCFS\t\t%d\t\t%d\n", fcfs_faults, n - fcfs_faults);
    printf("LRU\t\t%d\t\t%d\n", lru_faults, n - lru_faults);
    printf("Optimal\t\t%d\t\t%d\n", opt_faults, n - opt_faults);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_10
gcc Q2_Page_Replacement_Comparison.c -o q2
./q2

Sample Input:
Enter number of frames: 3
Enter number of pages: 12
Enter page reference string: 7 0 1 2 0 3 0 4 2 3 0 3

Sample Output:
--- Page Replacement Comparison ---
Algorithm	Page Faults	Page Hits
FCFS		10		2
LRU		9		3
Optimal		7		5
*/
