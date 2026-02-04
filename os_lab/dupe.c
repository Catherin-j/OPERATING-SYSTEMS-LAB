
#include <stdio.h>

int main()
{
	int n,i,j;
	printf("no of proccess?");
	scanf("%d",&n);
	int at[n],bt[n],ct[n],tut[n],wt[n],id[n],rt[n];
	for(i=0; i<n; i++) {
		id[i]=i+1;
		printf("atime??");
		scanf("%d",&at[i]);
		printf("btime?");
		scanf("%d",&bt[i]);
		rt[i]=bt[i];
	}


	int time=0,completed=0;
	int is_completed[100]= {0};
	float T_TUT=0,T_WT=0;
	int prev=-1;//to track previous process in Gantt Chart
	int gantt_index=0,gantt_t[100],gantt_p[100];
	while(completed<n) {
		int min_index=-1;
		int min_burst=9999;

		for(i=0; i<n; i++) {
			if(at[i]<=time && !is_completed[i] && rt[i]<min_burst && rt[i]>0) {
				min_index=i;
				min_burst=rt[i];
			}
		}

		if(min_index!=-1) {
		
				//printf("|p %d(%d- ",min_index+1,time);
				if(prev!=min_index) {
    gantt_p[gantt_index] = min_index + 1; // store process number (1-based)
    gantt_t[gantt_index] = time;         // store start time
    gantt_index++;
}
			
			rt[min_index]--;
			time++;

			if(rt[min_index]==0) {
				ct[min_index]=time;
				tut[min_index]=ct[min_index]-at[min_index];
				wt[min_index]=tut[min_index]-bt[min_index];
				T_TUT+=tut[min_index];
				T_WT+=wt[min_index];

				completed++;

				is_completed[min_index]=1;
			//	printf("%d )",time);
				
				prev=-1;
			} else {
				prev=min_index;
			}
		} else {
			time++;
		}

printf("\n\nGantt Chart:\n");

for(i = 0; i < gantt_index; i++) {
    printf("|  P%d  ", gantt_p[i]);
}
printf("|\n");

printf("%d", gantt_t[0]);
for(i = 1; i < gantt_index; i++) {
    printf("     %d", gantt_t[i]);
}
printf("     %d\n", time); // end time of last process



	}
	printf("\nProcess\tArrival\tBurst\tcompletion\tWaiting\tTurnaround\n");
	for (i = 0; i < n; i++) {
		printf("%d\t%d\t%d\t%d\t\t%d\t%d\n",id[i], at[i], bt[i],ct[i], wt[i], tut[i]);
	}

	// Print average waiting and turnaround times
	printf("\nAverage Waiting Time = %.2f", (float)T_WT / n);
	printf("\nAverage Turnaround Time = %.2f\n", (float)T_TUT / n);

	return 0;
}