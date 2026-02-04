//non preemptive
#include <stdio.h>
#include <stdbool.h>

int main() {
    int n,i;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    int arrival_time[n], burst_time[n], priority[n], remaining_time[n];
    int completion_time[n], turnaround_time[n], waiting_time[n];
    bool completed[n];

    // Input arrival time, burst time, and priority for each process
    for (int i = 0; i < n; i++) {
        printf("Enter arrival time for process P%d: ", i + 1);
        scanf("%d", &arrival_time[i]);
        printf("Enter burst time for process P%d: ", i + 1);
        scanf("%d", &burst_time[i]);
        printf("Enter priority for process P%d: ", i + 1);
        scanf("%d", &priority[i]);
       // remaining_time[i] = burst_time[i];*********************************************
        completed[i] = false;
    }

    int time = 0, total_completed = 0;
    float total_tut=0,total_wt=0;
    int gantt_index=0,gantt_t[100],gantt_p[100];
    
    while(total_completed<n){
        int high_p=-1;
        int selected_process=-1;
        
        // Find the process with the highest priority that has arrived and not completed
        
        for(i=0;i<n;i++){
            if(!completed[i]&& arrival_time[i]<=time){
                if(high_p==-1|| priority[i]<high_p){//******************
                    high_p=priority[i];
                    selected_process=i;
                }
            }
        }
        
        if(selected_process==-1){
            time++;
            continue;
        }
       // remaining_time[selected_process]--;**********************
       // time++;***************************************************
        
        gantt_p[gantt_index]=selected_process+1;
        gantt_t[gantt_index]=time;
        gantt_index++;
        //**********************************************************************if (remaining_time[selected_process]==0)
            time += burst_time[selected_process];
            completion_time[selected_process] = time;
            turnaround_time[selected_process] = completion_time[selected_process] - arrival_time[selected_process];
            waiting_time[selected_process] = turnaround_time[selected_process] - burst_time[selected_process];
            total_tut+=turnaround_time[selected_process];
            total_wt+=waiting_time[selected_process];
            completed[selected_process]=true;
            total_completed++;
        
    }
    
    printf("\nGantt Chart:\n");
    for(i=0;i<gantt_index;i++){
        printf(" P%d ",gantt_p[i]);
    }
    printf("\n");
    for(i=0;i<gantt_index;i++){
        printf(" %d ",gantt_t[i]);
    }
     printf("\t%d", time);
     printf("\n");
    printf("\nProcess\tArrival Time\tBurst Time\tPriority\tCompletion Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n",
               i + 1, arrival_time[i], burst_time[i], priority[i],
               completion_time[i], waiting_time[i], turnaround_time[i]);
    }
    // Print Average TT & WT
    printf("\nAverage Turnaround Time: %.3f\n", total_tut / n);
    printf("Average Waiting Time: %.3f\n", total_wt / n);
 return 0;   
}