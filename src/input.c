#include <stdio.h>
#include "deadlock.h"
void print_system(const System *s) {
    printf("\nAllocation:\n");
    for(int i=0;i<s->n;i++){ printf("P%d: ",i); for(int j=0;j<s->m;j++) printf("%d ",s->allocation[i][j]); puts("");}
    printf("Maximum:\n");
    for(int i=0;i<s->n;i++){ printf("P%d: ",i); for(int j=0;j<s->m;j++) printf("%d ",s->maximum[i][j]); puts("");}
    printf("Need:\n");
    for(int i=0;i<s->n;i++){ printf("P%d: ",i); for(int j=0;j<s->m;j++) printf("%d ",s->need[i][j]); puts("");}
    printf("Available: "); for(int j=0;j<s->m;j++) printf("%d ",s->available[j]); puts("");
}
int read_manual(System *s) {
    printf("Number of processes (1-%d): ",MAX_P); if(scanf("%d",&s->n)!=1)return 0;
    printf("Number of resource types (1-%d): ",MAX_R); if(scanf("%d",&s->m)!=1)return 0;
    if(s->n<1||s->n>MAX_P||s->m<1||s->m>MAX_R)return 0;
    puts("Enter Allocation matrix row by row:");
    for(int i=0;i<s->n;i++)for(int j=0;j<s->m;j++)if(scanf("%d",&s->allocation[i][j])!=1)return 0;
    puts("Enter Maximum matrix row by row:");
    for(int i=0;i<s->n;i++)for(int j=0;j<s->m;j++)if(scanf("%d",&s->maximum[i][j])!=1)return 0;
    printf("Enter Available vector: ");
    for(int j=0;j<s->m;j++)if(scanf("%d",&s->available[j])!=1)return 0;
    puts("Enter current Request matrix row by row (enter 0 if not waiting):");
    for(int i=0;i<s->n;i++)for(int j=0;j<s->m;j++)if(scanf("%d",&s->request[i][j])!=1)return 0;
    return 1;
}
int load_example(System *s,const char *path) {
    FILE *f=fopen(path,"r"); if(!f)return 0;
    int ok=fscanf(f,"%d%d",&s->n,&s->m)==2 && s->n>=1&&s->n<=MAX_P&&s->m>=1&&s->m<=MAX_R;
    if(ok) for(int i=0;i<s->n;i++)for(int j=0;j<s->m;j++)if(fscanf(f,"%d",&s->allocation[i][j])!=1)ok=0;
    if(ok) for(int i=0;i<s->n;i++)for(int j=0;j<s->m;j++)if(fscanf(f,"%d",&s->maximum[i][j])!=1)ok=0;
    if(ok) for(int j=0;j<s->m;j++)if(fscanf(f,"%d",&s->available[j])!=1)ok=0;
    if(ok) for(int i=0;i<s->n;i++)for(int j=0;j<s->m;j++)if(fscanf(f,"%d",&s->request[i][j])!=1)ok=0;
    fclose(f); return ok;
}
