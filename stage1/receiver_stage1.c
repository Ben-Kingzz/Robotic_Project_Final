#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep(ms)
#else
#include <unistd.h>
#define sleep_ms(ms) usleep(ms * 1000)
#endif
#define DATA_FILE "lidar_data.txt"
#define READY_FLAG "data_ready.flag"

int file_exists(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) { fclose(file); return 1; }
    return 0;
}

int main() {
    char line_buffer[256];
    printf("Process B (nav_planner) started.\n");
    while (1) { // polling loop
        printf("Waiting for new data...\n");
        while (!file_exists(READY_FLAG)) {
            sleep_ms(100);
        }
        if (remove(READY_FLAG) != 0) continue;
        
        printf("New data ready.\n");
        FILE *file = fopen(DATA_FILE, "r");
        if (file == NULL) { sleep_ms(1000); continue; } // retry if failed
        
        while (fgets(line_buffer, sizeof(line_buffer), file) != NULL) {
            printf("  %s", line_buffer);
        }
        fclose(file);
        sleep_ms(200);
    }
    return 0;
}
