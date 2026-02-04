#include<stdio.h>
int main(){
    int n,i,j;
    printf("enter the no of process");
    scanf("%d",&n);
    int at[n],bt[n],wt[n],tut[n],ct[n],rt[n];

    for(i=0;i<n;i++){
        printf("atime");
        scanf("%d",&at[i]);
        printf("btime");
        scanf("%d",&bt[i]);
        rt[i]=bt[i];//change
    }
  
    printf("\nGantt Chart:\n--------------------------------------------------\n");

    float total_wt=0,total_tut=0;
    int completed=0,time=0;
    int is_completed[100]={0};
    int prev=-1;//change

    while(completed<n){
        int min_index=-1;
        int min_burst=9999;

        for(i=0;i<n;i++){
            if((at[i]<=time)&&( !is_completed[i])&& rt[i]<min_burst && rt[i]>0){//change
                min_index=i;
                min_burst=rt[i];
            }
        }
        if(min_index!=-1){// change
            if(prev!=min_index){
                printf("|P %d(%d - ",min_index+1,time);

            }
            rt[min_index]--;
            time++;

            if(rt[min_index]==0){//change
             ct[min_index]=time;
            tut[min_index]=ct[min_index]-at[min_index];
            wt[min_index]=tut[min_index]-bt[min_index];

            total_tut+=tut[min_index];
            total_wt+=wt[min_index];

            completed++;
            is_completed[min_index]=1;
          
            printf("%d )",time);
            prev=-1;

            }  else{
                prev=min_index;
                }
        } else{
            time ++;
           }

    }

    
    printf("\nProcess\tArrival\tBurst\tcompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\n",i+1, at[i], bt[i],ct[i], wt[i], tut[i]);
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
    Set Remaining Time (RT[i]) = BT[i]

Initialize:
    time = 0
    completed = 0
    total_wt = 0
    total_tut = 0
    is_completed[i] = 0 for all processes
    prev = -1  (to track previous process in Gantt Chart)

While completed < n:
    Set min_index = -1
    Set min_burst = a large number (e.g., 9999)

    For each process i from 0 to n-1:
        If AT[i] <= time AND not completed AND RT[i] < min_burst AND RT[i] > 0:
            Update min_index = i
            Update min_burst = RT[i]

    If a process is found (min_index ≠ -1):
        If previous process ≠ current process:
            Print Gantt Chart start for current process

        Decrease RT[min_index] by 1
        Increase time by 1

        If RT[min_index] == 0:
            Set Completion Time = current time
            Calculate Turnaround Time = Completion Time - Arrival Time
            Calculate Waiting Time = Turnaround Time - Burst Time
            Add WT and TAT to totals
            Mark process as completed
            Increase completed count
            Print Gantt Chart end for current process
            Reset prev = -1
        Else:
            Set prev = min_index

    Else:
        Increase time by 1 (CPU idle)

Print process details: AT, BT, CT, WT, TAT

Print:
    Average Waiting Time = total_wt / n
    Average Turnaround Time = total_tut / n

End
*/