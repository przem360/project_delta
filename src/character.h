#ifndef CHARACTER_H
#define CHARACTER_H

#define CHARACTER_FILENAME "character.cfg"
#define MAX_INVENTORY      4
#define CHAR_NAME          "CHRIS"

struct player_character {
    char name[33];    /* default value: CHAR_NAME */
    char folder [33]; /* default value: 'default' */
    char variant;     /* shield variant: 'n' - none; 'd' - default, will be introduced later */
    int  max_health;  /* dice(6) + dice(6); */
    int  health;      /* at init health = max_health */
    int  body;        /* dice(6) + dice(6); */
    int  perception;  /* dice(6) + dice(6); */
    int  streetwise;  /* dice(6) + dice(6); */
    int  tech;        /* dice(6) + dice(6); */
    int  luck;        /* dice(6) + dice(6); */
    int  current_scene;                 /* index into scenes[], starts with 0 */
    int  inventory[MAX_INVENTORY];     /* 1 = owned, 0 = not owned, starts wit zeros */
    // int  story_variables[STORY_FLAG_COUNT]; /* story variables are part of game data, not character */
};

extern struct player_character protagonist;

void character_create_new(const char *name, const char *folder); /* creates new character in `protagonist` struct. */

int check_skills(char type, int difficulty);

int character_load(const char *path); /* Loads character info from `path` into `protagonist` */

int character_save(const char *path); /* Saves `protagonist` to text file. */

#endif /* CHARACTER_H */
