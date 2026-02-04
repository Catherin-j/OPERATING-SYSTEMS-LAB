// Online C compiler to run C program online
#include <stdio.h>

int main() {
    int n,i,j,atime[100],btime[100],ctime[100],wtime[100],tut_time[100];
    int total_tut=0,total_wt=0;
    
    printf("no of proccess?");
    scanf("%d",&n);
     for(i=0;i<n;i++){
            printf("atime??");
            scanf("%d",&atime[i]);
            printf("btime?");
            scanf("%d",&btime[i]);
    }
    
    for(i=0;i<n-1;i++){
        for(j=0;j<n-i-1;j++){
            if(atime[j]>atime[j+1] || atime[j]==atime[j+1] && btime[j]>btime[j+1]){
              int temp=atime[j];
                atime[j]=atime[j+1];
                atime[j+1]=temp;
                
                temp = btime[j];
                btime[j] = btime[j + 1];
                btime[j + 1] = temp;
            }
        }
    }
    int completed=0,time=0;
    int is_completed[100]={0};
    
    while(completed<n){
        int min_index=-1;
        int min_burst=9999;
        for(i=0;i<n;i++){
//The process with the shortest burst time that has already arrived is selected.
            if(atime[i]<=time && !is_completed[i] && btime[i]<min_burst){
                min_index=i;//min_index stores the index of the process with the shortest burst time.
                min_burst=btime[i];
            }
        }
        if(min_index==-1){
            time ++;//cpu idle
        }
        else{
            ctime[min_index]=time+btime[min_index];
            tut_time[min_index]=ctime[min_index]-atime[min_index];
            wtime[min_index]=tut_time[min_index]-btime[min_index];
            
            total_tut+=tut_time[min_index];
            total_wt+=wtime[min_index];
            
            completed++;
            time=ctime[min_index];
            is_completed[min_index]=1;
        }
    }
     printf("\nProcess\tArrival\tBurst\tcompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\n",i+1, atime[i], btime[i],ctime[i], wtime[i], tut_time[i]);
    }

    // Print average waiting and turnaround times
    printf("\nAverage Waiting Time = %.2f", (float)total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", (float)total_tut / n);

    return 0;
}/*Start

Input number of processes (n)

For each process i from 0 to n-1:
    Input Arrival Time (AT[i])
    Input Burst Time (BT[i])

Sort processes based on:
    - First by Arrival Time (ascending)
    - If Arrival Times are equal, then by Burst Time (ascending)

Initialize:
    time = 0
    completed = 0
    is_completed[i] = 0 for all processes
    total_waiting_time = 0
    total_turnaround_time = 0

While completed < n:
    Set min_index = -1
    Set min_burst = a very large number

    For each process i from 0 to n-1:
        If process has arrived (AT[i] <= time) AND not completed AND BT[i] < min_burst:
            Update min_index = i
            Update min_burst = BT[i]

    If no process is found (min_index == -1):
        Increment time by 1 (CPU is idle)
    Else:
        Compute Completion Time: CT[min_index] = time + BT[min_index]
        Compute Turnaround Time: TAT[min_index] = CT[min_index] - AT[min_index]
        Compute Waiting Time: WT[min_index] = TAT[min_index] - BT[min_index]

        Mark process as completed
        Update time = CT[min_index]
        Increment completed by 1

        Add WT[min_index] to total_waiting_time
        Add TAT[min_index] to total_turnaround_time

Print process-wise:
    Arrival Time, Burst Time, Completion Time, Waiting Time, Turnaround Time

Print:
    Average Waiting Time = total_waiting_time / n
    Average Turnaround Time = total_turnaround_time / n

End
*/