#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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

int file_exists(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) { fclose(file); return 1; }
    return 0;
}
void create_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) fclose(file);
}

int main() {
    int data_counter = 0;
    srand(time(NULL));
    printf("Stage 2 Sender Started.\n");
    remove(READY_FLAG); remove(ACK_FLAG);
    
    while (1) {
        data_counter++;
        FILE *file = fopen(DATA_FILE, "w");
        if (file) {
            fprintf(file, "package_id: %d\n", data_counter);
            fprintf(file, "verifier_code: %d\n", rand() % 1000);
            fclose(file);
        }
        create_file(READY_FLAG);
        printf("Sent package %d. Waiting for ACK...\n", data_counter);
        
        while (!file_exists(ACK_FLAG)) { // wait for receiver to confirm
            sleep_ms(50);
        }
        remove(ACK_FLAG); // clean up ack
        printf("ACK Received.\n");
        sleep_ms(1000); // simulate work
    }
    return 0;
}
