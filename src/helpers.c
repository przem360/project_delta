#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "helpers.h"

/* Trims trailing whitespace/newline in place. */
void trim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' || isspace((unsigned char)s[len - 1]))) {
        s[--len] = '\0';
    }
}

/* Splits a "key=value" line in place. Returns 1 on success, 0 if the line
 * should be skipped (blank, comment, malformed). */
int parse_line(char *line, char **key_out, char **value_out) {
    trim(line);
    if (line[0] == '\0' || line[0] == '#') return 0;

    char *eq = strchr(line, '=');
    if (eq == NULL) return 0;

    *eq = '\0';
    *key_out = line;
    *value_out = eq + 1;
    return 1;
}

void dice_seed(void) {
    srand((unsigned int)time(NULL));
}
 
int dice(int maxv) {
    int lower = 1;
    int upper = maxv;
    int rnum;
    rnum = (rand() % (upper - lower + 1)) + lower;
    return rnum;
}

/* ========== UI ========== */

int ui_wrap_text(const char *text, int width, char lines[][UI_MAX_WRAP_LINE_LEN], int max_lines) {
    int line = 0;
    int pos = 0;
    const char *p;

    if (text == NULL || width <= 0 || max_lines <= 0) { return 0; }

    p = text;
    lines[0][0] = '\0';

    while (*p && line < max_lines) {
        int word_len = 0;
        const char *word;

        /* Explicit newline */
        if (*p == '\n') {
            lines[line][pos] = '\0';
            line++;

            if (line >= max_lines) { break; }
            pos = 0;
            lines[line][0] = '\0';
            p++;
            continue;
        }

        /* Skip leading spaces */
        while (*p == ' ') { p++; }
        if (*p == '\0') { break; }
        if (*p == '\n') { continue; }

        word = p;

        while (*p && *p != ' ' && *p != '\n') {
            word_len++;
            p++;
        }

        /* Word longer than line width */
        if (word_len > width) { word_len = width; }

        /* Wrap before word if needed */
        if (pos > 0 && pos + 1 + word_len > width) {
            lines[line][pos] = '\0';
            line++;
            if (line >= max_lines) { break; }
            pos = 0;
        }

        /* Space between words */
        if (pos > 0) { lines[line][pos++] = ' '; }

        memcpy(&lines[line][pos], word, word_len);
        pos += word_len;

        lines[line][pos] = '\0';
    }

    if (line < max_lines && pos > 0) { line++; }

    return line;
}
