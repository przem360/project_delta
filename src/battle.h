#ifndef BATTLE_H
#define BATTLE_H

#define ENEMY_COUNT    8
#define PLAYER_DAMAGE  2   /* damage of a normal player hit */

struct enemy {
    char name[33];
    int  hp;       /* starting health */
    int  skill;    /* compared with protagonist.body each round */
    int  damage;   /* damage dealt per hit */
};

/* Indexed by scene.is_enemy */
extern const struct enemy enemies[ENEMY_COUNT];

/* Runs a whole fight for the scene at `scene_index` (its is_enemy must be set).
 * Sets selected_scene_id to scene.win_target_id on victory, or to "g08" on defeat.
 * Returns 1 = won, 0 = lost, -1 = player quit. */
int battle_run(int scene_index);

/* Generic helpers built on the scratch scene, so they work in txt/ncurses/SDL
 * without any backend-specific code. */
int show_choice(const char *text, int count, const char *const *labels); /* returns 1..count, -1 = quit */
int show_message(const char *text, const char *button);                  /* returns 1, -1 = quit */

#endif
