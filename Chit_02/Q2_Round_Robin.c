#include <stdio.h>

int main() {
    int n, tq, i;
    int at[20], bt[20], rt[20], ct[20], tat[20], wt[20];
    int in_queue[20] = {0};
    int queue[1000], front = 0, rear = 0;
    int time = 0, completed = 0;
    float total_tat = 0, total_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter Arrival Time and Burst Time for P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    while (completed < n) {
        if (front == rear) {
            int next_at = -1;
            for (i = 0; i < n; i++) {
                if (rt[i] > 0 && (next_at == -1 || at[i] < next_at)) {
                    next_at = at[i];
                }
            }
            if (time < next_at) {
                time = next_at;
            }
            for (i = 0; i < n; i++) {
                if (at[i] <= time && rt[i] > 0 && !in_queue[i]) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
        }

        int idx = queue[front++];
        int exec_time = (rt[idx] < tq) ? rt[idx] : tq;
        rt[idx] -= exec_time;
        time += exec_time;

        for (i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0 && !in_queue[i]) {
                queue[rear++] = i;
                in_queue[i] = 1;
            }
        }

        if (rt[idx] > 0) {
            queue[rear++] = idx;
        } else {
            completed++;
            ct[idx] = time;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            total_tat += tat[idx];
            total_wt += wt[idx];
        }
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
    printf("Average Waiting Time: %.2f\n", total_wt / n);

    return 0;
}

/*
Compile & Run (Ubuntu):
cd Chit_02
gcc Q2_Round_Robin.c -o q2
./q2

Sample Input:
Enter number of processes: 4
Enter Arrival Time and Burst Time for P1: 0 5
Enter Arrival Time and Burst Time for P2: 1 4
Enter Arrival Time and Burst Time for P3: 2 2
Enter Arrival Time and Burst Time for P4: 4 1
Enter Time Quantum: 2

Sample Output:
PID	AT	BT	CT	TAT	WT
P1	0	5	12	12	7
P2	1	4	11	10	6
P3	2	2	6	4	2
P4	4	1	9	5	4

Average Turnaround Time: 7.75
Average Waiting Time: 4.75
*/
