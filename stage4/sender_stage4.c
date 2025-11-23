#include <stdio.h>       // Standard I/O
#include <stdlib.h>      // Utilities
#include <time.h>        // Random seeding
#include <string.h>      // Strings

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep(ms)
#else
#include <unistd.h>
#define sleep_ms(ms) usleep(ms * 1000)
#endif

// File names for communication
#define DATA_FILE "lidar_data.txt"
#define READY_FLAG "data_ready.flag"
#define ACK_FLAG "data_received.flag"
#define LOG_FILE "system_log.txt"
#define LOG_LOCK "log.lock"

// Check file existence
int file_exists(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) { fclose(file); return 1; }
    return 0;
}

// Create empty file
void create_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) fclose(file);
}

// Thread-safe log function
void write_log(const char *message) {
    while (file_exists(LOG_LOCK)) { sleep_ms(10); } // Wait for log unlock
    create_file(LOG_LOCK); // Lock

    FILE *log = fopen(LOG_FILE, "a"); // Append
    if (log) {
        fprintf(log, "[Sensor_LIDAR] %s\n", message);
        fclose(log);
    }
    remove(LOG_LOCK); // Unlock
}

int main() {
    int data_counter = 0;   // package counter
    char log_msg[100];      // Log buffer
    srand(time(NULL));      // Seed random

    printf("Stage 4: Process A (Sensor) Started.\n");
    remove(READY_FLAG); remove(ACK_FLAG); // Clean old flags

    write_log("System started. Sensor online.");

    while (1) {
        data_counter++; // New package number

        FILE *file = fopen(DATA_FILE, "w"); // Open data file
        if (file) {
            fprintf(file, "package_id: %d\n", data_counter);   // Write ID
            fprintf(file, "angle: %.2f\n", (double)rand()/RAND_MAX); // Random angle
            fprintf(file, "range: %.2f\n", 10.0 + (double)rand()/RAND_MAX); // Random distance
            fclose(file);
        }

        sprintf(log_msg, "Data package %d written.", data_counter);
        write_log(log_msg);

        create_file(READY_FLAG); // Signal planner
        printf("[A] package %d sent. Waiting for ACK...\n", data_counter);

        while (!file_exists(ACK_FLAG)) { sleep_ms(50); } // Wait for acknowledgment
        remove(ACK_FLAG); // Clear flag

        printf("[A] ACK received.\n");
        sleep_ms(1000); // Delay before next scan
    }
    return 0;
}
