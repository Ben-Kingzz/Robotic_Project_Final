/* Draft: Mutex sender */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#define LOG "system_log.txt"
void log_msg(char *m) {
    FILE *f = fopen(LOG, "a"); // unsafe?? need to check
    fprintf(f, "[Sensor] %s\n", m);
    fclose(f);
}
