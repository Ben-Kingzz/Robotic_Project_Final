#include <stdio.h>       // Standard I/O
#include <stdlib.h>      // General utilities
#include <time.h>        // For random seeding
#include <string.h>      // String library

#ifdef _WIN32
#include <windows.h>     // Windows sleep
#define sleep_ms(ms) Sleep(ms)
#else
#include <unistd.h>      // Unix sleep
#define sleep_ms(ms) usleep(ms * 1000)
#endif

// IPC filenames
#define LIDAR_READY "data_ready.flag"
#define LIDAR_ACK "data_received.flag"
#define MOTOR_DATA "motor_data.txt"
#define MOTOR_READY "motor_cmd_ready.flag"
#define MOTOR_ACK "motor_cmd_complete.flag"
#define LOG_FILE "system_log.txt"
#define LOG_LOCK "log.lock"

// Check if file exists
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

// Thread-safe log writer
void write_log(const char *message) {
    while (file_exists(LOG_LOCK)) { sleep_ms(10); } // Wait for lock
    create_file(LOG_LOCK); // Lock log

    FILE *log = fopen(LOG_FILE, "a"); // Append mode
    if (log) {
        fprintf(log, "[Nav_Planner] %s\n", message);
        fclose(log);
    }
    remove(LOG_LOCK); // Release lock
}

int main() {
    int cmd_id = 0;           // Command counter
    char log_msg[100];        // Log buffer
    srand(time(NULL));        // Random seed

    printf("Stage 4: Process B (Planner) Started.\n");
    write_log("Planner module online.");

    remove(LIDAR_ACK); remove(MOTOR_READY); // Cleanup old flags

    while (1) {
        printf("[B] Waiting for Sensor...\n");

        while (!file_exists(LIDAR_READY)) { sleep_ms(50); } // Wait for sensor data

        remove(LIDAR_READY); // Consume ready flag
        create_file(LIDAR_ACK); // Send ACK to LIDAR

        write_log("Received sensor data. Processing SLAM.");
        printf("[B] Sensor data received.\n");

        cmd_id++; // Increment command ID

        FILE *fC = fopen(MOTOR_DATA, "w"); // Open motor command file
        if (fC) {
            fprintf(fC, "command_id: %d\n", cmd_id);       // Write ID
            fprintf(fC, "speed: %.2f\n",                  // Random speed
                    (double)rand()/RAND_MAX);
            fprintf(fC, "direction: FORWARD\n");          // Static direction
            fclose(fC);
        }

        create_file(MOTOR_READY); // Signal motor

        sprintf(log_msg, "Sent motor command %d.", cmd_id);
        write_log(log_msg);
        printf("[B] Command %d sent to Motor.\n", cmd_id);

        while (!file_exists(MOTOR_ACK)) { sleep_ms(50); } // Wait for motor ACK
        remove(MOTOR_ACK); // Clear flag

        write_log("Motor execution confirmed.");
    }
    return 0;
}
