#include <stdio.h>
#include <windows.h>
#define M_READY "motor_cmd_ready.flag"
#define M_ACK "motor_cmd_complete.flag"
#define M_DATA "motor_data.txt"

int exists(const char *n) { FILE *f=fopen(n,"r"); if(f){fclose(f);return 1;} return 0; }
void create(const char *n) { FILE *f=fopen(n,"w"); if(f)fclose(f); }

int main() {
    char buf[100];
    printf("Process C (Motor) Started.\n");
    remove(M_ACK);
    while(1) {
        while(!exists(M_READY)) Sleep(50); // wait for command
        FILE *f = fopen(M_DATA, "r");
        if(f) {
            printf("Executing:\n");
            while(fgets(buf,100,f)) printf(" %s", buf);
            fclose(f);
        }
        remove(M_READY);
        Sleep(500); // simulating hardware work
        create(M_ACK); // signal done
        printf("Done.\n");
    }
    return 0;
}
