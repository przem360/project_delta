#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "helpers.h"
#include "settings.h"

struct game_settings settings;

int settings_create_default_file(const char *path) {
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return 1; // Non-zero on failure
    }

    fprintf(file, "key_up=w\n");
    fprintf(file, "key_down=s\n");
    fprintf(file, "key_left=a\n");
    fprintf(file, "key_right=d\n");
    fprintf(file, "use_arrows=1\n");
    fprintf(file, "key_ok=return\n");
    fprintf(file, "key_cancel=escape\n");
    fprintf(file, "key_quit=q\n");
    fprintf(file, "joypad_enabled=1\n");
    fprintf(file, "ncurses_columns=80\n");
    fprintf(file, "log=1\n");

    fclose(file);
    return 0; // Success
}

int settings_load(const char *path) {
    // First, populate settings with default values in case the file is missing or partial
    snprintf(settings.key_up, sizeof(settings.key_up), "w");
    snprintf(settings.key_down, sizeof(settings.key_down), "s");
    snprintf(settings.key_left, sizeof(settings.key_left), "a");
    snprintf(settings.key_right, sizeof(settings.key_right), "d");
    settings.use_arrows = 1;
    snprintf(settings.key_ok, sizeof(settings.key_ok), "return");
    snprintf(settings.key_cancel, sizeof(settings.key_cancel), "escape");
    snprintf(settings.key_quit, sizeof(settings.key_quit), "q");
    settings.joypad_enabled = 1;
    settings.ncurses_columns = 80;
    settings.log = 1;

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        // Missing file is not treated as an error per specification
        return 0; 
    }

    char line[256];
    char *key;
    char *value;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (!parse_line(line, &key, &value)) {
            continue;
        }

        // Trim leading spaces from value if any
        while (*value && isspace((unsigned char)*value)) {
            value++;
        }

        if (strcmp(key, "key_up") == 0) {
            snprintf(settings.key_up, sizeof(settings.key_up), "%s", value);
        } else if (strcmp(key, "key_down") == 0) {
            snprintf(settings.key_down, sizeof(settings.key_down), "%s", value);
        } else if (strcmp(key, "key_left") == 0) {
            snprintf(settings.key_left, sizeof(settings.key_left), "%s", value);
        } else if (strcmp(key, "key_right") == 0) {
            snprintf(settings.key_right, sizeof(settings.key_right), "%s", value);
        } else if (strcmp(key, "use_arrows") == 0) {
            settings.use_arrows = atoi(value);
        } else if (strcmp(key, "key_ok") == 0) {
            snprintf(settings.key_ok, sizeof(settings.key_ok), "%s", value);
        } else if (strcmp(key, "key_cancel") == 0) {
            snprintf(settings.key_cancel, sizeof(settings.key_cancel), "%s", value);
        } else if (strcmp(key, "key_quit") == 0) {
            snprintf(settings.key_quit, sizeof(settings.key_quit), "%s", value);
        } else if (strcmp(key, "joypad_enabled") == 0) {
            settings.joypad_enabled = atoi(value);
        } else if (strcmp(key, "ncurses_columns") == 0) {
            settings.ncurses_columns = atoi(value);
        } else if (strcmp(key, "log") == 0) {
            settings.log = atoi(value);
        }
    }

    fclose(file);
    return 0; // Success
}

int settings_save(const char *path) {
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return 1; // Non-zero on failure
    }

    fprintf(file, "key_up=%s\n", settings.key_up);
    fprintf(file, "key_down=%s\n", settings.key_down);
    fprintf(file, "key_left=%s\n", settings.key_left);
    fprintf(file, "key_right=%s\n", settings.key_right);
    fprintf(file, "use_arrows=%d\n", settings.use_arrows);
    fprintf(file, "key_ok=%s\n", settings.key_ok);
    fprintf(file, "key_cancel=%s\n", settings.key_cancel);
    fprintf(file, "key_quit=%s\n", settings.key_quit);
    fprintf(file, "joypad_enabled=%d\n", settings.joypad_enabled);
    fprintf(file, "ncurses_columns=%d\n", settings.ncurses_columns);
    fprintf(file, "log=%d\n", settings.log);

    fclose(file);
    return 0; // Success
}