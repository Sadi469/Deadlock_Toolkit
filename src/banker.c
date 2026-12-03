#include <stdio.h>
#include "deadlock.h"
static int fits(const int *need,const int *work,int m){for(int j=0;j<m;j++)if(need[j]>work[j])return 0;return 1;}
int safety_check(System *s,int show_steps) {
    int work[MAX_R],finish[MAX_P]={0},sequence[MAX_P],count=0;
    for(int j=0;j<s->m;j++)work[j]=s->available[j];
    if(show_steps){printf("\nBanker's Safety Algorithm\nInitial Work: ");for(int j=0;j<s->m;j++)printf("%d ",work[j]);puts("");}
    int progress=1;
    while(progress){progress=0;for(int i=0;i<s->n;i++)if(!finish[i]&&fits(s->need[i],work,s->m)){
        for(int j=0;j<s->m;j++)work[j]+=s->allocation[i][j];
        finish[i]=1;sequence[count++]=i;progress=1;
        if(show_steps){printf("P%d can finish; Work becomes: ",i);for(int j=0;j<s->m;j++)printf("%d ",work[j]);puts("");}
    }}
    if(count==s->n){printf("SAFE STATE. Safe sequence: ");for(int k=0;k<count;k++)printf("P%d%s",sequence[k],k==count-1?"\n":" -> ");return 1;}
    printf("UNSAFE STATE. No complete safe sequence exists. Unfinished: ");
    for(int i=0;i<s->n;i++) if(!finish[i]) printf("P%d ",i);
    puts("");
    return 0;
}
int request_resources(System *s,int p,const int req[MAX_R],int show_steps){
    if(p<0||p>=s->n){puts("Invalid process number.");return 0;}
    for(int j=0;j<s->m;j++)if(req[j]<0||req[j]>s->need[p][j]){puts("Request denied: request exceeds the process's remaining Need or is negative.");return 0;}
    for(int j=0;j<s->m;j++)if(req[j]>s->available[j]){puts("Process must WAIT: requested resources are not currently available.");return 0;}
    int olda[MAX_R],oldv[MAX_R];for(int j=0;j<s->m;j++){olda[j]=s->allocation[p][j];oldv[j]=s->available[j];s->allocation[p][j]+=req[j];s->available[j]-=req[j];s->need[p][j]-=req[j];}
    if(show_steps)puts("Tentative allocation made. Checking safety...");
    int safe=safety_check(s,show_steps);
    if(safe){puts("REQUEST GRANTED.");return 1;}
    for(int j=0;j<s->m;j++){s->allocation[p][j]=olda[j];s->available[j]=oldv[j];s->need[p][j]+=req[j];}
    puts("REQUEST DENIED: system would become unsafe. Previous state restored (rollback).");return 0;
}
