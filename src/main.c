#include <stdio.h>
#include <string.h>
#include "deadlock.h"
int main(int argc,char **argv){
    System s={0};char error[160];
    puts("====================================");
    puts("       DEADLOCK DETECTIVES");
    puts("          DEADLOCK TOOLKIT");
    puts("====================================");
    if(argc==2){if(!load_example(&s,argv[1])){puts("Could not read example file.");return 1;}}
    else if(!read_manual(&s)){puts("Invalid or incomplete input.");return 1;}
    if(!validate_and_calculate(&s,error,sizeof(error))){printf("Input error: %s\n",error);return 1;}
    print_system(&s);
    int choice;
    do{
        puts("\nMENU\n1. Banker's safety check\n2. Deadlock detection\n3. Resource request\n4. Exit");
        printf("Choose: ");if(scanf("%d",&choice)!=1)break;
        if(choice==1)safety_check(&s,1);
        else if(choice==2)detect_deadlock(&s,1);
        else if(choice==3){int p,req[MAX_R]={0};printf("Process number (0-%d): ",s.n-1);scanf("%d",&p);printf("Request vector (%d values): ",s.m);for(int j=0;j<s.m;j++)scanf("%d",&req[j]);request_resources(&s,p,req,1);}
        else if(choice!=4)puts("Invalid choice.");
    }while(choice!=4);
    puts("Exiting Deadlock Detectives.");return 0;
}
