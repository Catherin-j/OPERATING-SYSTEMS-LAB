#include <stdio.h>
int find_op_replace(int pages[],int memory[],int index,int n,int frames){
    int farest=index,pos=-1,found=0;
    for(int i=0;i<frames;i++){
        for(int j=index;j<n;j++){
            if(memory[i]==pages[j]){
                if(j>farest){
                    farest=j;
                    pos=i;
                }
                found=1;
                break;
            }
        }
        if(!found)
        return i;
    }
    return (pos==-1)?0:pos ;
}
void opa(int pages[],int n ,int frames){
    int memory[frames],faults=0;
    for(int i=0;i<frames;i++) memory[i]=-1;
    printf("\nOptimal Page Replacement:\n");
    
    for(int i=0;i<n;i++){
       int hit=0;
        for(int j=0;j<frames;j++){
            if(memory[j]==pages[i]){
                hit=1;
                break;
            }
        }
        if(!hit){
            int pos=-1;
            for(int j=0;j<frames;j++){
                if(memory[j]==-1){
                    pos=j;
                    break;
                }
            }
            if(pos==-1)
           pos= find_op_replace( pages, memory,i+1,n, frames);
            
            memory[pos]=pages[i];
            faults++;
        }
        printf("Page %d: ",pages[i]);
        for(int j=0;j<frames;j++){
            if(memory[j]!=-1){
                printf("%d ",memory[j]);
            }
            else
            printf("-");
            
        }
        printf("\n");
    }
    
    int Hit=n-faults;
    printf("Total Page Faults: %d\n", faults);
    printf("Total Page Hit: %d\n", Hit);
}
int main()
{
    int pages[]={7,0,1,2,0,3,0,4};
    int n=sizeof(pages)/sizeof(pages[0]);
    int frames=3;
    
    opa(pages,n,frames);

    return 0;
}