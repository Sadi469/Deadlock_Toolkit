#ifndef DEADLOCK_H
#define DEADLOCK_H
#define MAX_P 10
#define MAX_R 10
typedef struct {
    int n, m;
    int allocation[MAX_P][MAX_R];
    int maximum[MAX_P][MAX_R];
    int available[MAX_R];
    int need[MAX_P][MAX_R];
    int request[MAX_P][MAX_R];
} System;
int validate_and_calculate(System *s, char *error, int error_size);
int safety_check(System *s, int show_steps);
int request_resources(System *s, int p, const int req[MAX_R], int show_steps);
int detect_deadlock(System *s, int show_steps);
void print_system(const System *s);
int load_example(System *s, const char *path);
int read_manual(System *s);
#endif
