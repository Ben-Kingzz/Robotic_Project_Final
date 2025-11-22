#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep(ms)
#else
#include <unistd.h>
#define sleep_ms(ms) usleep(ms * 1000)
#endif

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
        fprintf(log, "[Motor_Ctrl] %s\n", message);
        fclose(log);
    }
    remove(LOG_LOCK);
}

int main() {
    char line_buffer[256];
    int cmd_id_read = 0;
    char log_msg[100];

    printf("Stage 4: Process C (Motor) Started.\n");
    write_log("Motor Controller online.");
    remove(MOTOR_ACK);

    while (1) {
        printf("[C] Waiting for command...\n");
        while (!file_exists(MOTOR_READY)) { sleep_ms(50); }

        FILE *file = fopen(MOTOR_DATA, "r");
        if (file) {
            fscanf(file, "command_id: %d", &cmd_id_read);
            fclose(file);
        }

        remove(MOTOR_READY);

        sprintf(log_msg, "Executing command_id %d...", cmd_id_read);
        write_log(log_msg);
        printf("[C] Executing command %d...\n", cmd_id_read);

        sleep_ms(500);

        create_file(MOTOR_ACK);
        write_log("Command executed successfully.");
        printf("[C] Done.\n");
    }
    return 0;
}
