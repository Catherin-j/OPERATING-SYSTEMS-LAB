#include <stdio.h>
# define MAX_PROCESS 10

int main(){
    int n,i,j,tq,at[MAX_PROCESS],bt[MAX_PROCESS],remaining_bt[MAX_PROCESS],ct[MAX_PROCESS],rt[MAX_PROCESS],wt[MAX_PROCESS],tut[MAX_PROCESS];
    char id[MAX_PROCESS];
    float total_wt=0,total_tut=0;
    printf("enter the no of process");
    scanf("%d",&n);
    for(i=0;i<n;i++){
        id[i]='A'+i;
        printf("atime?");
        scanf("%d",&at[i]);
         printf("btime?");
        scanf("%d",&bt[i]);
        rt[i]=bt[i];
    }
         printf("time quantum:?");
        scanf("%d",& tq);
        // sort using atime
        for(i=0;i<n-1;i++){
            for(j=0;j<n-1-i;j++){
                if(at[j]>at[j+1]){
                    int temp=at[j];at[j]=at[j+1]; at[j+1]=temp;
                    temp=bt[j];bt[j]=bt[j+1];bt[j+1]=temp;
                    temp=rt[j];rt[j]=rt[j+1];rt[j+1]=temp;
                    char temp_char=id[j];id[j]=id[j+1];id[j+1]=temp_char;
                }
            }
            
        }
        int t=0;
        //for gant chart
        if(at[0]>0){
            t=at[0];
            printf("\n GANTT CHART");
            printf("| idle(0-%d)",at[0]);
        }else{
             printf("\n GANTT CHART---------------------------------------");
        }
        
        int queue[MAX_PROCESS],rear=0,front=0,completed=0;
        int visited[MAX_PROCESS]={0};
        
        queue[rear++]=0;
        visited[0]=1;
        while (completed<n){
            int index=queue[front++];
            if(rt[index]>0){
                int exe_time=(rt[index]<=tq)?rt[index]:tq;
                printf("|P%c(%d-%d)",id[index],t,exe_time+t);
                t+=exe_time;
                rt[index]-=exe_time;
            
            if(rt[index]==0){
                completed++;
                ct[index]=t;
                tut[index]=ct[index]-at[index];
                wt[index]=tut[index]-bt[index];
                total_wt+=wt[index];
                total_tut+=tut[index];
            }
            for(i=0;i<n;i++){
                if(!visited[i]&&at[i]<=t){
                    queue[rear++]=i;
                    visited[i]=1;
                    
                }
            }
            if(rt[index]>0){
                queue[rear++]=index;
            }
        }
    }  
        printf("|\n--------------------------------------------------\n");

    // Print Process Table
    printf("\nJob\tAT\tBT\tFT\tTT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("%c\t%d\t%d\t%d\t%d\t%d\n", id[i], at[i], bt[i], ct[i], tut[i], wt[i]);
    }

    // Print Average TT & WT
    printf("\nAverage Turnaround Time: %.3f\n", total_tut / n);
    printf("Average Waiting Time: %.3f\n", total_wt / n);
        return 0;
}