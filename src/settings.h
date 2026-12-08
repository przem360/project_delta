#ifndef SETTINGS_H
#define SETTINGS_H

#define GAME_TITLE "Project Delta"
#define GAME_VERSION "0.01"

/* Filename for the settings config file, read/written in the working directory. */
#define SETTINGS_FILENAME "settings.cfg"

/* Holds everything the user can configure in settings.cfg:
 * input key bindings, joypad toggle (SDL build), and display/logging options. */
struct game_settings {
    char key_up[17];
    char key_down[17];
    char key_left[17];
    char key_right[17];
    int  use_arrows;       /* if >0 will allow the use of arrows, even along with other keys or joypad. */
    char key_ok[17];
    char key_cancel[17];
    char key_quit[17];
    int  joypad_enabled;   /* 0/1, SDL build only */
    int  ncurses_columns;  /* ncurses build, maybe text build also */
    int  log;              /* 0/1, force logging on/off */
};

extern struct game_settings settings;

/* Creates `path` with predefined default settings. Intended for first-run
 * setup (e.g. when settings.cfg doesn't exist yet). Returns 0 on success,
 * non-zero on failure. */
int settings_create_default_file(const char *path);

/* Loads settings from `path` into `settings`. If the file can't be opened,
 * `settings` is filled with default values and 0 is returned (missing file is
 * not treated as an error). Returns non-zero only on unexpected I/O error. */
int settings_load(const char *path);

/* Writes `settings` to `path` in key=value format, overwriting any existing
 * file. Returns 0 on success, non-zero on failure. */
int settings_save(const char *path);

#endif /* SETTINGS_H */
