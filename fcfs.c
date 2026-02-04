#include <stdio.h>

struct fcfs {
    int pid;
    int btime;
    int wtime;
    int ttime;
};

int main() {
    int n, i;
    int totwtime = 0, totttime = 0;
    
    printf("FCFS Scheduling\n");
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct fcfs p[n];

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter the burst time of process %d: ", p[i].pid);
        scanf("%d", &p[i].btime);
    }

    // First process has 0 waiting time
    p[0].wtime = 0;
    p[0].ttime = p[0].btime; // Turnaround time = Burst time for first process

    for (i = 1; i < n; i++) {
        p[i].wtime = p[i - 1].wtime + p[i - 1].btime;
        p[i].ttime = p[i].wtime + p[i].btime;
        totwtime += p[i].wtime;
        totttime += p[i].ttime;
    }

    // Add first process values to totals
    totwtime += p[0].wtime;
    totttime += p[0].ttime;

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t\t%d\n", p[i].pid, p[i].btime, p[i].wtime, p[i].ttime);
    }

    printf("\nTotal Waiting Time: %d", totwtime);
    printf("\nAverage Waiting Time: %.2f", (float)totwtime / n);
    printf("\nTotal Turnaround Time: %d", totttime);
    printf("\nAverage Turnaround Time: %.2f\n", (float)totttime / n);

    return 0;
}
