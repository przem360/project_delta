#include <stdio.h>
#include <stdarg.h>
#include "log.h"

static int log_on = 1;

void log_set_enabled(int enabled) {
    log_on = enabled ? 1 : 0;
}

int log_is_enabled(void) {
    return log_on;
}

int var_log(const char *format, ...) {
    if (log_on == 0) {
        return 0;
    }

    FILE *fp = fopen(LOGFILE, "a");
    if (fp == NULL) {
        printf("Error opening the file %s\n", LOGFILE);
        return -1;
    }

    va_list valist;
    va_start(valist, format);

    fprintf(fp, "\n");
    while (*format != '\0') {
        switch (*format++) {
            case 's':
                fprintf(fp, "%s ", va_arg(valist, const char *));
                break;
            case 'd':
                fprintf(fp, "%d ", va_arg(valist, int));
                break;
            case 'f':
                fprintf(fp, "%f ", va_arg(valist, double));
                break;
            default:
                /* unknown marker character - ignored, no argument consumed */
                break;
        }
    }

    va_end(valist);
    fclose(fp);
    return 0;
}

int clean_log(void) {
    if (remove(LOGFILE) != 0) {
        /* remove() fails if the file doesn't exist too; treat that as fine */
        FILE *fp = fopen(LOGFILE, "r");
        if (fp == NULL) {
            return 0;
        }
        fclose(fp);
        return -1;
    }
    return 0;
}
