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

void create_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) fclose(file);
}

int main() {
    int data_counter = 0;
    srand(time(NULL)); // init random seed
    printf("Process A (sensor_lidar) started.\n");
    remove(READY_FLAG); // clean up old flags
    while (1) {
        data_counter++;
        int verifier_code = data_counter * 13 % 1000;
        printf("Writing package %d...\n", data_counter);
        FILE *file = fopen(DATA_FILE, "w");
        if (file == NULL) return 1; // error checking
        
        fprintf(file, "package_id: %d\n", data_counter);
        fprintf(file, "verifier_code: %d\n", verifier_code);
        fprintf(file, "angle_min: %.2f\n", -2.0 + (double)rand()/RAND_MAX);
        fprintf(file, "range_0: %.2f\n", 5.0 + (double)rand()/RAND_MAX * 10.0);
        fclose(file);
        
        create_file(READY_FLAG); // signal ready
        sleep_ms(1000);  // wait 1 sec
    }
    return 0;
}
