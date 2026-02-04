#include<stdio.h>
#include <limits.h>
void lru(int pages[] ,int n ,int frames){
   int  memory[frames],time[frames],t=0,faults=0;
    for(int i=0;i<frames;i++) memory[i]=-1;
    
      printf("\nLRU Page Replacement:\n");
     for (int i=0;i<n;i++){
        int hit=0;
        for(int j=0;j<frames;j++){
           if(memory[j]==pages[i]){
             hit =1;
           time[j]=t++;
           break;
        }
    }
    if(!hit){
        int lru_index=0,min_time=INT_MAX;
        for(int j=0;j<frames;j++){
            if(memory[j]==-1){
                lru_index=j;
                break;
            }
            if(time[j]<min_time){
                min_time=time[j];
                lru_index=j;
            }
        }
        memory[lru_index]=pages[i];
        time[lru_index]=t++;
        faults++;
        }
        printf("Pages %d: ",pages[i]);
        for(int j=0;j<frames;j++){
            if(memory[j]!=-1){
                printf("%d ",memory[j]);
            }
        } printf("\n");
        
     }
     
       int Hit=n-faults;
       float H_ratio=(float)Hit/n;
        printf("Total Page Faults: %d\n", faults);
        printf("Total Page Hits: %d\n", Hit);
        printf("Total Page Hit Ratio: %d/%d ,%f\n",Hit,n ,H_ratio);
}
int main(){
    int pages[]={7,0,1,2,0,3,0,4};
    int n=sizeof(pages)/sizeof(pages[0]);
    int frames=3;
    lru(pages,n,frames);
    return 0;
}
