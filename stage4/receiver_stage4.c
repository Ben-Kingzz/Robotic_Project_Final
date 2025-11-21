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

#define LIDAR_READY "data_ready.flag"
#define LIDAR_ACK "data_received.flag"
#define MOTOR_DATA "motor_data.txt"
#define MOTOR_READY "motor_cmd_ready.flag"
#define MOTOR_ACK "motor_cmd_complete.flag"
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
    while (file_exists(LOG_LOCK)) { sleep_ms(10); }
    create_file(LOG_LOCK);

    FILE *log = fopen(LOG_FILE, "a");
    if (log) {
        fprintf(log, "[Nav_Planner] %s\n", message);
        fclose(log);
    }
    remove(LOG_LOCK);
}

int main() {
    int cmd_id = 0;
    char log_msg[100];
    srand(time(NULL));

    printf("Stage 4: Process B (Planner) Started.\n");
    write_log("Planner module online.");

    remove(LIDAR_ACK); remove(MOTOR_READY);

    while (1) {
        printf("[B] Waiting for Sensor...\n");
        while (!file_exists(LIDAR_READY)) { sleep_ms(50); }

        remove(LIDAR_READY);
        create_file(LIDAR_ACK);

        write_log("Received sensor data. Processing SLAM.");
        printf("[B] Sensor data received.\n");

        cmd_id++;
        FILE *fC = fopen(MOTOR_DATA, "w");
        if (fC) {
            fprintf(fC, "command_id: %d\n", cmd_id);
            fprintf(fC, "speed: %.2f\n", (double)rand()/RAND_MAX);
            fprintf(fC, "direction: FORWARD\n");
            fclose(fC);
        }

        create_file(MOTOR_READY);

        sprintf(log_msg, "Sent motor command %d.", cmd_id);
        write_log(log_msg);
        printf("[B] Command %d sent to Motor.\n", cmd_id);

        while (!file_exists(MOTOR_ACK)) { sleep_ms(50); }
        remove(MOTOR_ACK);

        write_log("Motor execution confirmed.");
    }
    return 0;
}
