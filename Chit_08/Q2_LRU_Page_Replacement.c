#include <stdio.h>

int main() {
    int frames_count, n, i, j, k;
    int pages[100], frames[20], last_used[20];
    int faults = 0, hits = 0, time = 0;

    do {
        printf("Enter number of frames (minimum 3): ");
        scanf("%d", &frames_count);
        if (frames_count < 3) {
            printf("Frame size must be at least 3.\n");
        }
    } while (frames_count < 3);

    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);

    printf("Enter page reference string: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    for (i = 0; i < frames_count; i++) {
        frames[i] = -1;
        last_used[i] = 0;
    }

    printf("\nPage\tFrames\t\tStatus\n");
    for (i = 0; i < n; i++) {
        int page = pages[i];
        int found = 0;
        time++;

        for (j = 0; j < frames_count; j++) {
            if (frames[j] == page) {
                found = 1;
                last_used[j] = time;
                hits++;
                break;
            }
        }

        if (!found) {
            int pos = -1;
            for (j = 0; j < frames_count; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }
            }
            if (pos == -1) {
                pos = 0;
                for (j = 1; j < frames_count; j++) {
                    if (last_used[j] < last_used[pos]) {
                        pos = j;
                    }
                }
            }
            frames[pos] = page;
            last_used[pos] = time;
            faults++;
        }

        printf("%d\t", page);
        for (k = 0; k < frames_count; k++) {
            if (frames[k] != -1) {
                printf("%d ", frames[k]);
            } else {
                printf("- ");
            }
        }
        printf("\t\t%s\n", found ? "Hit" : "Fault");
    }

    printf("\nTotal Page Faults: %d\n", faults);
    printf("Total Page Hits: %d\n", hits);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_08
gcc Q2_LRU_Page_Replacement.c -o q2
./q2

Sample Input:
Enter number of frames (minimum 3): 3
Enter number of pages in reference string: 12
Enter page reference string: 7 0 1 2 0 3 0 4 2 3 0 3

Sample Output:
Page	Frames		Status
7	7 - - 		Fault
0	7 0 - 		Fault
1	7 0 1 		Fault
2	2 0 1 		Fault
0	2 0 1 		Hit
3	2 0 3 		Fault
0	2 0 3 		Hit
4	4 0 3 		Fault
2	4 0 2 		Fault
3	4 3 2 		Fault
0	0 3 2 		Fault
3	0 3 2 		Hit

Total Page Faults: 9
Total Page Hits: 3
*/
