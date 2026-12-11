#include <stdio.h>
#include <string.h>
#include "battle.h"
#include "scenes.h"
#include "character.h"
#include "helpers.h"
#include "globals.h"
#include "ui.h"
#include "log.h"

#define GAMEOVER_SCENE_ID "g08"

/* name, sprite { file, x, y, w, h }, max_hp, hp, skill, damage, respawn.
 * Sprite files are placeholders: put <file>.png into UI_ENEMY_SPRITE_DIR. */
struct enemy enemies[ENEMY_COUNT] = {
    { "Gatekeeper",      { "gatekeeper", 100, 40, 0, 0 }, 5, 5, 5, 1, 0 },  /* 0: g06 */
    { "Guard",           { "gatekeeper", 100, 40, 0, 0 }, 5, 5, 5, 1, 0 },  /* 0: g06 */
    { "Lab Horror",      { "lab_horror", 200, 40, 0, 0 }, 6, 6, 6, 2, 0 },  /* 1: g30 */
    { "Rival Leader",    { "rival_leader", 200, 40, 0, 0 }, 7, 7, 7, 2, 0 },  /* 2: g40 */
    { "Security Drone",  { "security_drone", 200, 40, 0, 0 }, 8, 8, 6, 2, 0 },  /* 3: g47 */
    { "Tunnel Scavs",    { "tunnel_scavs", 200, 40, 0, 0 }, 5, 5, 6, 1, 0 },  /* 4: g50 */
    { "Tunnel Stalker",  { "tunnel_stalker", 200, 40, 0, 0 }, 6, 6, 7, 2, 0 },  /* 5: g54 */
    { "Engineer",        { "engineer", 200, 40, 0, 0 }, 6, 6, 7, 1, 0 },  /* 6: g58 */
    { "Cargo Beast",     { "cargo_beast", 200, 40, 0, 0 }, 7, 7, 6, 2, 0 },  /* 7: g76 */
};

void battle_init(void) {
    int i;
    for (i = 0; i < ENEMY_COUNT; i++) { enemies[i].hp = enemies[i].max_hp; }
}

int enemy_alive(int enemy_index) {
    return enemy_index >= 0 && enemy_index < ENEMY_COUNT && enemies[enemy_index].hp > 0;
}

/* Backdrop of the scene the current battle was started from. show_choice() applies it
 * to the scratch scene, because scene_scratch() wipes the scene on every call. */
static char backdrop_illustration[11] = "";
static char backdrop_sprite_type[21]  = "";
static int  backdrop_sprite_x = 0, backdrop_sprite_y = 0;
static int  backdrop_sprite_w = 0, backdrop_sprite_h = 0;
static struct sprite_pos backdrop_enemy_pos;
static int  backdrop_is_enemy = -1;

static void backdrop_set(const struct scene *sc) {
    snprintf(backdrop_illustration, sizeof(backdrop_illustration), "%s", sc->illustration);
    snprintf(backdrop_sprite_type, sizeof(backdrop_sprite_type), "%s", sc->sprite_type);
    backdrop_sprite_x = sc->sprite_x;  backdrop_sprite_y = sc->sprite_y;
    backdrop_sprite_w = sc->sprite_w;  backdrop_sprite_h = sc->sprite_h;
    backdrop_enemy_pos    = sc->enemy_pos;
    backdrop_is_enemy     = sc->is_enemy;
}

static void backdrop_clear(void) {
    backdrop_illustration[0] = '\0';
    backdrop_sprite_type[0] = '\0';
    backdrop_sprite_x = backdrop_sprite_y = backdrop_sprite_w = backdrop_sprite_h = 0;
    memset(&backdrop_enemy_pos, 0, sizeof(backdrop_enemy_pos));
    backdrop_is_enemy = -1;
}

/* Victory: the enemy is dead for good (HP 0). Next scene = win target. */
static int battle_won(int si) {
    int eidx = scenes[si].is_enemy;
    snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", scenes[si].win_target_id);
    if (eidx >= 0 && eidx < ENEMY_COUNT) { enemies[eidx].hp = 0; }
    backdrop_clear();
    return 1;
}

/* ---------- generic screens (reuse ui_show_scene via the scratch scene) ---------- */

int show_choice(const char *text, int count, const char *const *labels) {
    struct scene *s = scene_scratch();

    snprintf(s->illustration, sizeof(s->illustration), "%s", backdrop_illustration);
    snprintf(s->sprite_type, sizeof(s->sprite_type), "%s", backdrop_sprite_type);
    s->sprite_x = backdrop_sprite_x;  s->sprite_y = backdrop_sprite_y;
    s->sprite_w = backdrop_sprite_w;  s->sprite_h = backdrop_sprite_h;
    s->enemy_pos    = backdrop_enemy_pos;
    s->is_enemy     = backdrop_is_enemy;
    snprintf(s->scene_text, sizeof(s->scene_text), "%s", text);

    char saved[sizeof(selected_scene_id)];
    int i, r;

    if (count > MAX_ACTIONS) { count = MAX_ACTIONS; }
    snprintf(s->scene_text, sizeof(s->scene_text), "%s", text);
    for (i = 0; i < count; i++) {
        snprintf(s->actions[i], sizeof(s->actions[i]), "%s", labels[i]);
        strcpy(s->actions_target_ids[i], SCRATCH_SCENE_ID);
    }

    strcpy(saved, selected_scene_id);
    r = ui_show_scene(SCRATCH_SCENE_ID, 0);
    strcpy(selected_scene_id, saved);   /* the UI overwrote it; we don't want that */
    return r;
}

int show_message(const char *text, const char *button) {
    const char *labels[1];
    labels[0] = button;
    return show_choice(text, 1, labels);
}

/* ---------- one round of combat ---------- */

enum { ACT_ATTACK = 1, ACT_DEFEND = 2, ACT_LUCK = 3 };

static void hurt_player(int dmg) {
    protagonist.health -= dmg;
    if (protagonist.health < 0) { protagonist.health = 0; }
}

static void battle_round(struct enemy *e, int action, char *log, size_t n) {
    int p, r, roll;

    switch (action) {
    case ACT_ATTACK:
        p = protagonist.body + dice(6);
        r = e->skill + dice(6);
        if (p > r) {
            e->hp -= PLAYER_DAMAGE;
            snprintf(log, n, "You strike %s for %d.  (%d vs %d)", e->name, PLAYER_DAMAGE, p, r);
        } else if (p < r) {
            hurt_player(e->damage);
            snprintf(log, n, "%s hits you for %d.  (%d vs %d)", e->name, e->damage, p, r);
        } else {
            snprintf(log, n, "Both of you miss.  (%d vs %d)", p, r);
        }
        break;

    case ACT_DEFEND:
        /* guarded stance: +3 to your roll, enemy damage reduced by 1, a won roll only scratches (1 dmg) */
        p = protagonist.body + dice(6) + 3;
        r = e->skill + dice(6);
        if (p > r) {
            e->hp -= 1;
            snprintf(log, n, "You parry and counter for 1.  (%d vs %d)", p, r);
        } else if (p < r) {
            int dmg = e->damage - 1;
            hurt_player(dmg);
            snprintf(log, n, "You block most of it, taking %d.  (%d vs %d)", dmg, p, r);
        } else {
            snprintf(log, n, "You hold your guard.  (%d vs %d)", p, r);
        }
        break;

    case ACT_LUCK:
    default:
        roll = dice(6) + dice(6);
        if (roll <= protagonist.luck) {
            e->hp -= PLAYER_DAMAGE * 2;
            snprintf(log, n, "Lucky! A perfect hit for %d.  (rolled %d, luck %d)", PLAYER_DAMAGE * 2, roll, protagonist.luck);
        } else {
            hurt_player(e->damage + 1);
            snprintf(log, n, "Luck fails. %s hits you for %d.  (rolled %d, luck %d)", e->name, e->damage + 1, roll, protagonist.luck);
        }
        break;
    }
    if (e->hp < 0) { e->hp = 0; }
}

/* ---------- full battle ---------- */

int battle_run(int si) {
    /* Respawning enemies come back at full health every time their scene is entered */
    if (scenes[si].is_enemy >= 0 && scenes[si].is_enemy < ENEMY_COUNT && enemies[scenes[si].is_enemy].respawn) {
        enemies[scenes[si].is_enemy].hp = enemies[scenes[si].is_enemy].max_hp;
    }
    /* Enemy already dead: skip the fight and the scene text, offer a way on */
    if (scenes[si].is_enemy >= 0 && scenes[si].is_enemy < ENEMY_COUNT && !enemy_alive(scenes[si].is_enemy)) {
        int r;
        backdrop_set(&scenes[si]);
        backdrop_is_enemy = -1;   /* nothing to draw: the enemy is gone */
        snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", scenes[si].win_target_id);
        r = show_message("You won this fight already.", "Continue");
        backdrop_clear();
        return (r < 0) ? -1 : 1;   /* show_message restored selected_scene_id to win_target_id */
    }
    if (lose_next_battle == 1) {
        var_log("s", "Forced battle lost.");
        lose_next_battle = 0;
        //snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", GAMEOVER_SCENE_ID);
        return 0;
    }
    if (win_next_battle == 1 || win_all == 1) {
        var_log("s", "Forced battle won.");
        win_next_battle = 0;
        return battle_won(si);
    }
    backdrop_set(&scenes[si]);
    static const char *const actions[3] = { "Attack", "Defend and counter", "Gamble on luck" };
    const char *fight_btn[1] = { "Fight!" };
    struct enemy *e;
    char intro[321], win_id[11], text[321], log[200];
    int eidx, c;

    snprintf(intro, sizeof(intro), "%s", scenes[si].scene_text);
    snprintf(win_id, sizeof(win_id), "%s", scenes[si].win_target_id);
    eidx = scenes[si].is_enemy;

    if (eidx < 0 || eidx >= ENEMY_COUNT) {
        var_log("ss", "battle_run(): bad enemy index in scene", scenes[si].id);
        return battle_won(si);
    }

    e = &enemies[eidx];
    log[0] = '\0';
    var_log("ssd", "battle start:", e->name, e->hp);

    if (show_choice(intro, 1, fight_btn) < 0) { return -1; }

    while (e->hp > 0 && protagonist.health > 0) {
        snprintf(text, sizeof(text), "%s   HP %d/%d\n\n%s", e->name, e->hp, e->max_hp,
                 log[0] ? log : "Choose your move.");
        c = show_choice(text, 3, actions);
        if (c < 0) { return -1; }
        battle_round(e, c, log, sizeof(log));
        var_log("sdd", log, e->hp, protagonist.health);
    }

    if (e->hp <= 0) {
        snprintf(text, sizeof(text), "%s\n\n%s is down.", log, e->name);
        snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", win_id);
        backdrop_is_enemy = -1;   /* enemy is dead: stop drawing it on the last screen */
        if (show_message(text, "Continue") < 0) { return -1; }
        /* show_message restores selected_scene_id to what we just set */
        return battle_won(si);
    }

    snprintf(text, sizeof(text), "%s\n\nYour strength gives out. Everything goes dark.", log);
    snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", GAMEOVER_SCENE_ID);
    if (show_message(text, "Continue") < 0) { return -1; }
    backdrop_clear();
    return 0;
}
