#include <stdio.h>
#include "deadlock.h"
int validate_and_calculate(System *s, char *error, int error_size) {
    if (!s || s->n < 1 || s->n > MAX_P || s->m < 1 || s->m > MAX_R) {
        snprintf(error,error_size,"Process/resource count must be between 1 and %d.",MAX_P); return 0;
    }
    for(int j=0;j<s->m;j++) if(s->available[j]<0) {
        snprintf(error,error_size,"Available resources cannot be negative."); return 0;
    }
    for(int i=0;i<s->n;i++) for(int j=0;j<s->m;j++) {
        if(s->allocation[i][j]<0 || s->maximum[i][j]<0 || s->request[i][j]<0) {
            snprintf(error,error_size,"Allocation, Max and Request values cannot be negative."); return 0;
        }
        if(s->maximum[i][j] < s->allocation[i][j]) {
            snprintf(error,error_size,"Max must be greater than or equal to Allocation (P%d, R%d).",i,j); return 0;
        }
        s->need[i][j]=s->maximum[i][j]-s->allocation[i][j];
    }
    return 1;
}
