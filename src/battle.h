#ifndef BATTLE_H
#define BATTLE_H

#include "sprite.h"

#define ENEMY_COUNT    9
#define PLAYER_DAMAGE  2   /* damage of a normal player hit */

struct enemy {
    char name[33];
    struct sprite_overlay sprite;  /* default sprite and position; a scene may override x/y (scene.enemy_pos) */
    int  max_hp;   /* full health */
    int  hp;       /* current health; 0 = defeated (battle_init() sets it to max_hp) */
    int  skill;    /* compared with protagonist.body each round */
    int  damage;   /* damage dealt per hit */
    int  respawn;  /* 1 = hp is restored to max_hp every time the player enters a scene with this enemy */
};

/* Indexed by scene.is_enemy. Not const: hp is runtime state. */
extern struct enemy enemies[ENEMY_COUNT];

/* Restores every enemy to full health (hp = max_hp). Call once at start / on a new game. */
void battle_init(void);
int  enemy_alive(int enemy_index);   /* 1 if index is valid and its HP > 0 */

/* Runs a whole fight for the scene at `scene_index` (its is_enemy must be set).
 * Sets selected_scene_id to scene.win_target_id on victory, or to "g08" on defeat.
 * If the enemy is already dead, shows a short "already won" screen with a Continue
 * button leading to win_target_id (counts as a win).
 * Returns 1 = won, 0 = lost, -1 = player quit. */
int battle_run(int scene_index);

/* Generic helpers built on the scratch scene, so they work in txt/ncurses/SDL
 * without any backend-specific code. */
int show_choice(const char *text, int count, const char *const *labels); /* returns 1..count, -1 = quit */
int show_message(const char *text, const char *button);                  /* returns 1, -1 = quit */

#endif
