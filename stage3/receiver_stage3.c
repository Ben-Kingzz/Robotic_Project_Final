#include <stdio.h>
#include <windows.h>
#define L_READY "data_ready.flag"
#define L_ACK "data_received.flag"
#define M_READY "motor_cmd_ready.flag"
#define M_ACK "motor_cmd_complete.flag"
#define M_DATA "motor_data.txt"

int exists(const char *f) { FILE *p=fopen(f,"r"); if(p){fclose(p);return 1;} return 0; }
void create(const char *f) { FILE *p=fopen(f,"w"); if(p)fclose(p); }

int main() {
    int cmd=0;
    printf("Planner Stage 3.\n");
    remove(L_ACK); remove(M_READY);
    while(1) {
        while(!exists(L_READY)) Sleep(50);
        remove(L_READY);
        create(L_ACK);
        printf("Sensor Data OK.\n");

        cmd++;
        FILE *f = fopen(M_DATA, "w");
        if(f) { fprintf(f, "cmd: %d\n", cmd); fclose(f); }
        create(M_READY);
        
        while(!exists(M_ACK)) Sleep(50);
        remove(M_ACK);
        printf("Motor Done.\n");
    }
    return 0;
}
