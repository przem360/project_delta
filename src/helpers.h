#ifndef HELPERS_H
#define HELPERS_H

void trim(char *s);
int parse_line(char *line, char **key_out, char **value_out);

void dice_seed(void);
int dice(int maxv);

/* ========== UI ========== */

#define UI_MAX_WRAP_LINES     64
#define UI_MAX_WRAP_LINE_LEN  256

int ui_wrap_text(const char *text, int width, char lines[][UI_MAX_WRAP_LINE_LEN],int max_lines);

#endif