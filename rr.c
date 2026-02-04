#include <stdio.h>
#include <limits.h>

struct process {
    int pid;
    int atime;
    int btime;
    int rtime;
    int ctime;
    int wtime;
    int ttime;
};

int main() {
    int n, i, completed = 0, curtime = 0, min_idx;
    int totwtime = 0, totttime = 0;
    
    printf("rr");
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct process p[n];

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter the arrival time of process %d: ", p[i].pid);
        scanf("%d", &p[i].atime);
        printf("Enter the burst time of process %d: ", p[i].pid);
        scanf("%d", &p[i].btime);
        p[i].rtime = p[i].btime; // Initialize remaining time
    }
    printf("\nEnter the time quantum: ");
    scanf("%d", &time_quantum);
    // Scheduling Loop
    while (completed < n) {
        min_idx = -1;
        int min_time = INT_MAX;

        // Find the process with the shortest remaining time that has arrived
        for (i = 0; i < n; i++) {
            if (p[i].atime <= curtime && p[i].rtime > 0 && p[i].rtime < min_time) {
                min_time = p[i].rtime;
                min_idx = i;
            }
        }

        if (min_idx == -1) {
            // No process is ready; CPU is idle.
            curtime++;
        } else {
            
            // Execute the process for one time unit
            p[min_idx].rtime--;
            curtime++;

            // If the process finishes execution
            if (p[min_idx].rtime == 0) {
                p[min_idx].ctime = curtime;
                p[min_idx].ttime = p[min_idx].ctime - p[min_idx].atime;
                p[min_idx].wtime = p[min_idx].ttime - p[min_idx].btime;
                
                totwtime += p[min_idx].wtime;
                totttime += p[min_idx].ttime;
                completed++;
            }
        }
    }
   

    // Process Table Output
    printf("\nProcess Table:\n");
    printf("+---------+--------------+------------+----------------+--------------+-----------------+\n");
    printf("| Process | Arrival Time | Burst Time | Completion Time| Waiting Time | Turnaround Time |\n");
    printf("+---------+--------------+------------+----------------+--------------+-----------------+\n");
    for (i = 0; i < n; i++) {
        printf("|   P%-3d |      %-3d    |     %-3d   |       %-3d     |      %-3d   |       %-3d     |\n",
               p[i].pid, p[i].atime, p[i].btime, p[i].ctime, p[i].wtime, p[i].ttime);
        printf("+---------+--------------+------------+----------------+--------------+-----------------+\n");
    }

    printf("\nTotal Waiting Time: %d", totwtime);
    printf("\nAverage Waiting Time: %.2f", (float)totwtime / n);
    printf("\nTotal Turnaround Time: %d", totttime);
    printf("\nAverage Turnaround Time: %.2f\n", (float)totttime / n);

    return 0;
}
