#include <stdio.h>       // Standard I/O library for file and console operations
#include <stdlib.h>      // Standard library for general utilities
#include <string.h>      // String handling functions

#ifdef _WIN32
#include <windows.h>     // Windows-specific sleep functions
#define sleep_ms(ms) Sleep(ms) // Define sleep_ms as Sleep for Windows
#else
#include <unistd.h>      // Unix sleep function
#define sleep_ms(ms) usleep(ms * 1000) // Define sleep_ms for Unix (microseconds)
#endif

// Filenames used for inter-process communication
#define MOTOR_DATA "motor_data.txt"
#define MOTOR_READY "motor_cmd_ready.flag"
#define MOTOR_ACK "motor_cmd_complete.flag"
#define LOG_FILE "system_log.txt"
#define LOG_LOCK "log.lock"

// Function to check if a file exists
int file_exists(const char *filename) {
    FILE *file = fopen(filename, "r"); // Try opening file in read mode
    if (file) { fclose(file); return 1; } // If opened successfully, file exists
    return 0; // Otherwise, file does not exist
}

// Function to create an empty file
void create_file(const char *filename) {
    FILE *file = fopen(filename, "w"); // Create file in write mode
    if (file) fclose(file); // Close file immediately
}

// Thread-safe logger using file lock
void write_log(const char *message) {
    while (file_exists(LOG_LOCK)) { sleep_ms(10); } // Wait if log is busy
    create_file(LOG_LOCK); // Lock log file

    FILE *log = fopen(LOG_FILE, "a"); // Open log in append mode
    if (log) {
        fprintf(log, "[Motor_Ctrl] %s\n", message); // Write message
        fclose(log);
    }
    remove(LOG_LOCK); // Release lock
}

int main() {
    char line_buffer[256]; // Unused buffer (can be removed)
    int cmd_id_read = 0;   // Variable to store command_id from file
    char log_msg[100];     // Log message buffer

    printf("Stage 4: Process C (Motor) Started.\n"); // Console output
    write_log("Motor Controller online."); // Log system startup
    remove(MOTOR_ACK); // Remove old ACK flag if exists

    while (1) { // Infinite main loop
        printf("[C] Waiting for command...\n"); // Console message

        while (!file_exists(MOTOR_READY)) { sleep_ms(50); } // Wait for command flag

        FILE *file = fopen(MOTOR_DATA, "r"); // Open motor data file
        if (file) {
            fscanf(file, "command_id: %d", &cmd_id_read); // Read command_id
            fclose(file); // Close file
        }

        remove(MOTOR_READY); // Remove command flag

        sprintf(log_msg, "Executing command_id %d...", cmd_id_read); // Format log
        write_log(log_msg); // Write log
        printf("[C] Executing command %d...\n", cmd_id_read); // Print current task

        sleep_ms(500); // Simulate motor execution

        create_file(MOTOR_ACK); // Signal task complete
        write_log("Command executed successfully."); // Log success
        printf("[C] Done.\n"); // Console message
    }
    return 0; // Never reached
}
