#include <stdio.h>

struct Process {
    int pid, bt, pr;
};

void fcfs(struct Process p[], int n) {
    int wt[n], tat[n];
    float total_wt = 0, total_tat = 0;

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = p[i - 1].bt + wt[i - 1];

    printf("\nFCFS Scheduling:\nPID\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        tat[i] = p[i].bt + wt[i];
        total_wt += wt[i];
        total_tat += tat[i];
        printf("%d\t%d\t%d\t%d\n", p[i].pid, p[i].bt, wt[i], tat[i]);
    }

    printf("Average Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);
}

void sjf(struct Process p[], int n) {
    struct Process temp;
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (p[i].bt > p[j].bt) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
    fcfs(p, n);
}

void priorityScheduling(struct Process p[], int n) {
    struct Process temp;
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (p[i].pr > p[j].pr) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
    fcfs(p, n);
}

void roundRobin(struct Process p[], int n, int quantum) {
    int rem_bt[n], wt[n], tat[n], time = 0;
    float total_wt = 0, total_tat = 0;

    for (int i = 0; i < n; i++) {
        rem_bt[i] = p[i].bt;
        wt[i] = 0;
    }

    int done;
    do {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (rem_bt[i] > 0) {
                done = 0;
                if (rem_bt[i] > quantum) {
                    time += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    time += rem_bt[i];
                    wt[i] = time - p[i].bt;
                    rem_bt[i] = 0;
                }
            }
        }
    } while (!done);

    printf("\nRound Robin Scheduling (Quantum = %d):\nPID\tBT\tWT\tTAT\n", quantum);
    for (int i = 0; i < n; i++) {
        tat[i] = p[i].bt + wt[i];
        total_wt += wt[i];
        total_tat += tat[i];
        printf("%d\t%d\t%d\t%d\n", p[i].pid, p[i].bt, wt[i], tat[i]);
    }

    printf("Average Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);
}

int main() {
    struct Process p[20];
    int n = 3, choice, quantum, extra;

    p[0] = (struct Process){1, 5, 2};
    p[1] = (struct Process){2, 3, 1};
    p[2] = (struct Process){3, 8, 4};

    printf("Already added %d processes:\n", n);
    for (int i = 0; i < n; i++) {
        printf("PID: %d, BT: %d, Priority: %d\n", p[i].pid, p[i].bt, p[i].pr);
    }

    printf("\nDo you want to add more processes? Enter number of extra processes: ");
    scanf("%d", &extra);

    for (int i = n; i < n + extra; i++) {
        p[i].pid = i + 1;
        printf("Process %d - Burst Time: ", p[i].pid);
        scanf("%d", &p[i].bt);
        printf("Process %d - Priority (lower = higher): ", p[i].pid);
        scanf("%d", &p[i].pr);
    }
    n += extra;

    do {
        printf("\nCPU Scheduling Menu:\n");
        printf("1. FCFS\n2. SJF\n3. Priority Scheduling\n4. Round Robin\n5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                fcfs(p, n);
                break;
            case 2:
                sjf(p, n);
                break;
            case 3:
                priorityScheduling(p, n);
                break;
            case 4:
                printf("Enter Time Quantum: ");
                scanf("%d", &quantum);
                roundRobin(p, n, quantum);
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
