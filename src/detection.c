
#include <stdio.h>
#include "deadlock.h"
static int request_fits(const int *request,const int *work,int m){
    for(int j=0;j<m;j++) if(request[j]>work[j]) return 0;
    return 1;
}
int detect_deadlock(System *s,int show_steps){
    int work[MAX_R],finish[MAX_P];
    for(int j=0;j<s->m;j++) work[j]=s->available[j];
    for(int i=0;i<s->n;i++){
        int zero=1;
        for(int j=0;j<s->m;j++) if(s->allocation[i][j]) zero=0;
        finish[i]=zero;
    }
    if(show_steps){printf("\\nMultiple-Instance Deadlock Detection\\nInitial Work: ");for(int j=0;j<s->m;j++)printf("%d ",work[j]);puts("");}
    int progress=1;
    while(progress){
        progress=0;
        for(int i=0;i<s->n;i++) if(!finish[i] && request_fits(s->request[i],work,s->m)){
            for(int j=0;j<s->m;j++) work[j]+=s->allocation[i][j];
            finish[i]=1; progress=1;
            if(show_steps){printf("P%d can finish; Work: ",i);for(int j=0;j<s->m;j++)printf("%d ",work[j]);puts("");}
        }
    }
    int found=0;
    for(int i=0;i<s->n;i++) if(!finish[i]){
        if(!found) printf("DEADLOCK DETECTED. Processes involved: ");
        printf("P%d ",i); found=1;
    }
    if(!found) puts("NO DEADLOCK DETECTED."); else puts("");
    return found;
}
