#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "character.h"
#include "helpers.h"
#include "log.h"

struct player_character protagonist;
char variant;     /* shield variant: 'n' - none; 'd' - default. New characters start with 'd' */

static void set_name(const char *name) {
    if (name != NULL && name[0] != '\0') {
        strncpy(protagonist.name, name, sizeof(protagonist.name) - 1);
    } else {
        strncpy(protagonist.name, CHAR_NAME, sizeof(protagonist.name) - 1);
    }
    protagonist.name[sizeof(protagonist.name) - 1] = '\0';
}

static void set_folder(const char *folder) {
    if (folder != NULL && folder[0] != '\0') {
        strncpy(protagonist.folder, folder, sizeof(protagonist.folder) - 1);
    } else {
        strncpy(protagonist.folder, "sprites", sizeof(protagonist.folder) - 1);
    }
    protagonist.folder[sizeof(protagonist.folder) - 1] = '\0';
}

static void roll_stats(void) {
    protagonist.max_health = dice(6) + dice(6);
    protagonist.health     = protagonist.max_health;
    protagonist.body       = dice(6) + dice(6);
    protagonist.perception = dice(6) + dice(6);
    protagonist.streetwise = dice(6) + dice(6);
    protagonist.tech       = dice(6) + dice(6);
    protagonist.luck       = dice(6) + dice(6);
}

static void reset_progress(void) {
    protagonist.current_scene = 0;
    memset(protagonist.inventory, 0, sizeof(protagonist.inventory));
}

void character_create_new(const char *name, const char *folder) {
    set_name(name);
    set_folder(folder);
    protagonist.variant = 'd';
    roll_stats();
    reset_progress();
}

int check_skills(char type, int difficulty) {
    int stat;
    int roll;
    int target;
    int passed;
    char name[2];

    name[0] = type;
    name[1] = '\0';
    var_log("ss", "check_skills() type:", name);

    switch (type) {
        case 'b': stat = protagonist.body;       break;
        case 'p': stat = protagonist.perception; break;
        case 's': stat = protagonist.streetwise; break;
        case 't': stat = protagonist.tech;       break;
        case 'l': stat = protagonist.luck;       break;
        default:
            var_log("ss", "check_skills(): unknown test type, counted as failed:", name);
            return 0;
    }

    roll   = dice(6) + dice(6);
    target = stat + 3 - difficulty;
    passed = (roll <= target);

    var_log("sssdsdsds", "test", name,
            "stat", stat, "difficulty", difficulty,
            "roll", roll, passed ? "PASSED" : "FAILED");
    return passed;
}

int character_load(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return 0; // Failure to open file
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

        if (strcmp(key, "name") == 0) {
            // Remove surrounding quotes if present
            if (value[0] == '"') value++;
            size_t len = strlen(value);
            if (len > 0 && value[len - 1] == '"') value[len - 1] = '\0';
            snprintf(protagonist.name, sizeof(protagonist.name), "%s", value);
        } 
        else if (strcmp(key, "folder") == 0) {
            if (value[0] == '"') value++;
            size_t len = strlen(value);
            if (len > 0 && value[len - 1] == '"') value[len - 1] = '\0';
            snprintf(protagonist.folder, sizeof(protagonist.folder), "%s", value);
        } 
        else if (strcmp(key, "variant") == 0) {
            // Expecting format like `n`
            if (value[0] == '`') value++;
            protagonist.variant = value[0];
        } 
        else if (strcmp(key, "max_health") == 0) {
            protagonist.max_health = atoi(value);
        } 
        else if (strcmp(key, "health") == 0) {
            protagonist.health = atoi(value);
        } 
        else if (strcmp(key, "body") == 0) {
            protagonist.body = atoi(value);
        } 
        else if (strcmp(key, "perception") == 0) {
            protagonist.perception = atoi(value);
        } 
        else if (strcmp(key, "streetwise") == 0) {
            protagonist.streetwise = atoi(value);
        } 
        else if (strcmp(key, "tech") == 0) {
            protagonist.tech = atoi(value);
        } 
        else if (strcmp(key, "luck") == 0) {
            protagonist.luck = atoi(value);
        } 
        else if (strcmp(key, "current_scene") == 0) {
            protagonist.current_scene = atoi(value);
        } 
        else if (strcmp(key, "inventory") == 0) {
            // Parse comma-separated values like 0,0,0,0
            char *token = strtok(value, ",");
            int i = 0;
            while (token != NULL && i < MAX_INVENTORY) {
                while (*token && isspace((unsigned char)*token)) token++;
                protagonist.inventory[i++] = atoi(token);
                token = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
    return 1; // Success
}

int character_save(const char *path) {
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return 0; // Failure to open file
    }

    // Write standard fields
    fprintf(file, "name = \"%s\"\n", protagonist.name);
    fprintf(file, "folder = \"%s\"\n", protagonist.folder);
    fprintf(file, "variant = `%c`\n", protagonist.variant);
    fprintf(file, "max_health = %d\n", protagonist.max_health);
    fprintf(file, "health = %d\n", protagonist.health);
    fprintf(file, "body = %d\n", protagonist.body);
    
    // Note: fixing the typo 'percepction' from your example to match your struct member 'perception'
    fprintf(file, "perception = %d\n", protagonist.perception);
    
    fprintf(file, "streetwise = %d\n", protagonist.streetwise);
    fprintf(file, "tech = %d\n", protagonist.tech);
    fprintf(file, "luck = %d\n", protagonist.luck);
    fprintf(file, "current_scene = %d\n", protagonist.current_scene);

    // Write the inventory array as comma-separated values
    fprintf(file, "inventory = ");
    for (int i = 0; i < MAX_INVENTORY; i++) {
        fprintf(file, "%d", protagonist.inventory[i]);
        if (i < MAX_INVENTORY - 1) {
            fprintf(file, ",");
        }
    }
    fprintf(file, "\n");

    fclose(file);
    return 1; // Success
}