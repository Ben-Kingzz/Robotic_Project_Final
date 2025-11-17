#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep(ms)
#else
#include <unistd.h>
#define sleep_ms(ms) usleep(ms * 1000)
#endif
#define READY_FLAG "data_ready.flag"
#define ACK_FLAG "data_received.flag"
#define DATA_FILE "lidar_data.txt"

int file_exists(const char *f) { FILE *p=fopen(f,"r"); if(p){fclose(p);return 1;} return 0; }
void create_file(const char *f) { FILE *p=fopen(f,"w"); if(p)fclose(p); }

int main() {
    char buf[256];
    printf("Stage 2 Receiver Started.\n");
    remove(ACK_FLAG);
    while (1) {
        while (!file_exists(READY_FLAG)) sleep_ms(50);
        
        FILE *file = fopen(DATA_FILE, "r");
        if (file) {
            while (fgets(buf, 256, file)) printf("  %s", buf);
            fclose(file);
        }
        remove(READY_FLAG);
        create_file(ACK_FLAG);  // tell sender we are done
        printf("Sent ACK.\n");
    }
    return 0;
}
