#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 
#define MAX 50 
#define ITERATIONS 5000 
 
int abs(int x){ 
    return x < 0 ? -x : x; 
} 
 
int calculate_seek(int head,int req[],int order[],int n){ 
    int total=0,pos=head; 
    for(int i=0;i<n;i++){ 
        total+=abs(req[order[i]]-pos); 
        pos=req[order[i]]; 
    } 
    return total; 
} 
 
void fcfs(int order[],int n){ 
    for(int i=0;i<n;i++) order[i]=i; 
} 
 
void sstf(int head,int req[],int order[],int n){ 
    int used[MAX]={0},pos=head; 
    for(int i=0;i<n;i++){ 
        int best=-1,min=99999; 
        for(int j=0;j<n;j++){ 
            if(!used[j] && abs(req[j]-pos)<min){ 
                min=abs(req[j]-pos); 
                best=j; 
            } 
        } 
        order[i]=best; 
        used[best]=1; 
        pos=req[best]; 
    } 
} 
 
void shuffle(int arr[],int n){ 
    for(int i=0;i<n;i++) arr[i]=i; 
    for(int i=n-1;i>0;i--){ 
        int j=rand()%(i+1); 
        int temp=arr[i]; 
        arr[i]=arr[j]; 
        arr[j]=temp; 
    } 
} 
 
void ai_random(int head,int req[],int best[],int n){ 
    int temp[MAX],best_seek=999999; 
    for(int i=0;i<ITERATIONS;i++){ 
        shuffle(temp,n); 
        int seek=calculate_seek(head,req,temp,n); 
        if(seek<best_seek){ 
            best_seek=seek; 
            for(int j=0;j<n;j++) best[j]=temp[j]; 
        } 
    } 
} 
 
int print_result(char name[],int head,int req[],int order[],int n){ 
    int total=calculate_seek(head,req,order,n); 
    printf("\n%s Order: ",name); 
    for(int i=0;i<n;i++) printf("%d ",req[order[i]]); 
    printf("\nTotal Head Movement = %d\n",total); 
    return total; 
} 
 
int main(){ 
    int n,head,req[MAX],order1[MAX],order2[MAX],order3[MAX]; 
    int fcfs_seek,sstf_seek,ai_seek; 
    printf("Enter number of requests: "); 
    scanf("%d",&n); 
    printf("Enter request values:\n"); 
    for(int i=0;i<n;i++) scanf("%d",&req[i]); 
    printf("Enter head position: "); 
    scanf("%d",&head); 
    srand(time(0)); 
    fcfs(order1,n); 
    sstf(head,req,order2,n); 
    ai_random(head,req,order3,n); 
    fcfs_seek=print_result("FCFS",head,req,order1,n); 
    sstf_seek=print_result("SSTF",head,req,order2,n); 
    ai_seek=print_result("AI Random",head,req,order3,n); 
    printf("\n---- COMPARISON ----\n"); 
printf("FCFS Seek Time  : %d\n",fcfs_seek); 
printf("SSTF Seek Time  : %d\n",sstf_seek); 
printf("AI Seek Time    : %d\n",ai_seek); 
if(ai_seek<=sstf_seek && ai_seek<=fcfs_seek) printf("Best Algorithm: AI Based\n"); 
else if(sstf_seek<=fcfs_seek) printf("Best Algorithm: SSTF\n"); 
else printf("Best Algorithm: FCFS\n"); 
return 0; 
} 