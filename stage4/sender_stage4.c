#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep(ms)
#else
#include <unistd.h>
#define sleep_ms(ms) usleep(ms * 1000)
#endif

#define DATA_FILE "lidar_data.txt"
#define READY_FLAG "data_ready.flag"
#define ACK_FLAG "data_received.flag"
#define LOG_FILE "system_log.txt"
#define LOG_LOCK "log.lock"

int file_exists(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) { fclose(file); return 1; }
    return 0;
}

void create_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) fclose(file);
}

void write_log(const char *message) {
    while (file_exists(LOG_LOCK)) { sleep_ms(10); } // busy wait for lock
    create_file(LOG_LOCK); // acquire lock

    FILE *log = fopen(LOG_FILE, "a");
    if (log) {
        fprintf(log, "[Sensor_LIDAR] %s\n", message);
        fclose(log);
    }
    remove(LOG_LOCK);
}

int main() {
    int data_counter = 0;
    char log_msg[100];
    srand(time(NULL));

    printf("Stage 4: Process A (Sensor) Started.\n");
    remove(READY_FLAG); remove(ACK_FLAG);

    write_log("System started. Sensor online.");

    while (1) {
        data_counter++;
        FILE *file = fopen(DATA_FILE, "w");
        if (file) {
            fprintf(file, "package_id: %d\n", data_counter);
            fprintf(file, "angle: %.2f\n", (double)rand()/RAND_MAX);
            fprintf(file, "range: %.2f\n", 10.0 + (double)rand()/RAND_MAX);
            fclose(file);
        }

        sprintf(log_msg, "Data package %d written.", data_counter);
        write_log(log_msg);

        create_file(READY_FLAG);
        printf("[A] package %d sent. Waiting for ACK...\n", data_counter);

        while (!file_exists(ACK_FLAG)) { sleep_ms(50); }
        remove(ACK_FLAG);

        printf("[A] ACK received.\n");
        sleep_ms(1000);
    }
    return 0;
}
