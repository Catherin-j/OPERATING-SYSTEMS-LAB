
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
            if(atime[j]>atime[j+1]){
              int temp=atime[j];
                atime[j]=atime[j+1];
                atime[j+1]=temp;
                
                temp = btime[j];
                btime[j] = btime[j + 1];
                btime[j + 1] = temp;
            }
        }
    }
    wtime[0]=0;
    ctime[0]=atime[0]+btime[0];
    tut_time[0]=ctime[0]-atime[0];
    total_tut+=tut_time[0];
    total_wt+=wtime[0];
    
    for(i=1;i<n;i++){
        
        if(ctime[i-1]<atime[i]){
            //cpu idle
            ctime[i]=atime[i]+btime[i];
        }
        else{
            ctime[i]=ctime[i-1]+btime[i];
            //completion time of the previous process+burst time
        }
        tut_time[i]=ctime[i]-atime[i];
        wtime[i]=tut_time[i]-btime[i];
        
        total_tut+=tut_time[i];
        total_wt+=wtime[i];
    }
     printf("\nProcess\tArrival\tBurst\tcompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\n",i+1, atime[i], btime[i],ctime[i], wtime[i], tut_time[i]);
    }

    // Print average waiting and turnaround times
    printf("\nAverage Waiting Time = %.2f", (float)total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", (float)total_tut / n);

    return 0;
}