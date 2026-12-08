#include <stdio.h>
#include <ctype.h>
#include <ncurses.h>
#include <string.h>
#include "scenes.h"
#include "character.h"
#include "helpers.h"
#include "settings.h"
#include "ui_nc.h"
#include "globals.h"

#include <ctype.h>
#include <string.h>
#include <ncurses.h>

int ui_nc_print_wrapped(int row, int col, int width, const char *text) {
    int x = col;
    int y = row;
    const char *p = text;

    while (*p) {
        int word_len = 0;
        const char *word = p;
        /* Explicit newline */
        if (*p == '\n') {
            y++;
            x = col;
            p++;
            continue;
        }
        /* Skip leading spaces */
        while (*p == ' '){ p++; }

        word = p;

        while (*p && *p != ' ' && *p != '\n') {
            word_len++;
            p++;
        }

        if (word_len == 0) { continue; }

        /* Need to wrap? */
        if (x != col && x + 1 + word_len > col + width) {
            y++;
            x = col;
        }

        /* Space before word */
        if (x != col) {
            mvaddch(y, x, ' ');
            x++;
        }

        mvaddnstr(y, x, word, word_len);
        x += word_len;
    }

    return y + 1;
}

int ui_nc_init(void) {
    // Initialize ncurses screen
    if (initscr() == NULL) {
        fprintf(stderr, "Error: ncurses initscr() failed.\n");
        return -1; // Return error code, ui.c will handle the fallback
    }

    // Configure ncurses settings
    cbreak();             // Line buffering disabled, pass characters immediately
    noecho();             // Don't echo typed characters
    keypad(stdscr, TRUE); // Enable reading special keys (arrows, function keys)
    curs_set(0);          // Hide the terminal cursor

    return 0; // Success
}

int ui_nc_show_scene(const char *sid, int force_alt) {
    int current_scene_index;
    int action_count = 0;
    int selected = 0;
    int ch;
    int i;
    int row;
    int ui_width;

    current_scene_index = get_scene_index_by_id(sid);

    /* Count available actions */
    for (i = 0; i < 4; i++)
    {
        if (((force_alt<=0)) && (scenes[current_scene_index].actions[i][0] != '\0')){ action_count++; }
        if (((force_alt >0)) && (scenes[current_scene_index].actions_alt[i][0] != '\0')){ action_count++; }
    }

    if (action_count == 0) { return -1; }

    while (1)
    {
        ui_width = COLS;

        if (settings.ncurses_columns > 0 && settings.ncurses_columns < ui_width) {
            ui_width = settings.ncurses_columns;
        }

        erase();

        /* Header */
        mvprintw(0, 0, "%s   HP %d/%d", protagonist.name, protagonist.health, protagonist.max_health);

        mvhline(1, 0, '=', ui_width);

        /* Scene description */
        //mvprintw(3, 0, "%s", scenes[current_scene_index].scene_text);
        row = 5;
        if (force_alt<=0) { row = ui_nc_print_wrapped(row, 0, ui_width, scenes[current_scene_index].scene_text); }
        else { row = ui_nc_print_wrapped(row, 0, ui_width, scenes[current_scene_index].scene_text_alt); }
        row++;

        // mvhline(row, 0, '-', ui_width);
        // row += 2;
        mvhline(row++, 0, '-', ui_width);

        /* Actions */
        for (i = 0; i < action_count; i++)
        {
            if (i == selected) { attron(A_REVERSE); }
            if (force_alt<=0) { mvprintw(row + i, 2, "%s", scenes[current_scene_index].actions[i]); }
            else { mvprintw(row + i, 2, "%s", scenes[current_scene_index].actions_alt[i]); }
            if (i == selected) { attroff(A_REVERSE); }
        }

        mvhline(LINES - 2, 0, '=', ui_width);

        mvprintw(LINES - 1, 0, "Up/Down: Move   Enter: Select");

        refresh();

        ch = getch();

        if (ch == KEY_UP ||(settings.use_arrows && ch == settings.key_up[0])){
            selected--;
            if (selected < 0) { selected = action_count - 1; }
            continue;
        }

        if (ch == KEY_DOWN || (settings.use_arrows && ch == settings.key_down[0])) {
            selected++;
            if (selected >= action_count){ selected = 0; }
            continue;
        }

        if (ch == '\n' || ch == KEY_ENTER || ch == 10 || ch == 13 || ch == settings.key_ok[0]) {
            if (force_alt<=0) { snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", scenes[current_scene_index].actions_target_ids[selected]); }
            else { snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", scenes[current_scene_index].actions_target_ids_alt[selected]); }
            return selected + 1;
        }
    }
}

void ui_nc_close(void) {
    endwin();
}