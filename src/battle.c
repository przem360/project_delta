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

/* name, hp, skill, damage */
const struct enemy enemies[ENEMY_COUNT] = {
    { "Gatekeeper",      5, 5, 1 },  /* 0: g06 */
    { "Lab Horror",      6, 6, 2 },  /* 1: g30 */
    { "Rival Leader",    7, 7, 2 },  /* 2: g40 */
    { "Security Drone",  8, 6, 2 },  /* 3: g47 */
    { "Tunnel Scavs",    5, 6, 1 },  /* 4: g50 */
    { "Tunnel Stalker",  6, 7, 2 },  /* 5: g54 */
    { "Engineer",        6, 7, 1 },  /* 6: g58 */
    { "Cargo Beast",     7, 6, 2 },  /* 7: g76 */
};

/* Backdrop of the scene the current battle was started from. show_choice() applies it
 * to the scratch scene, because scene_scratch() wipes the scene on every call. */
static char backdrop_illustration[11] = "";
static char backdrop_sprite_type[21]  = "";
static int  backdrop_sprite_x = 0, backdrop_sprite_y = 0;
static int  backdrop_sprite_w = 0, backdrop_sprite_h = 0;

static void backdrop_set(const struct scene *sc) {
    snprintf(backdrop_illustration, sizeof(backdrop_illustration), "%s", sc->illustration);
    snprintf(backdrop_sprite_type, sizeof(backdrop_sprite_type), "%s", sc->sprite_type);
    backdrop_sprite_x = sc->sprite_x;  backdrop_sprite_y = sc->sprite_y;
    backdrop_sprite_w = sc->sprite_w;  backdrop_sprite_h = sc->sprite_h;
}

static void backdrop_clear(void) {
    backdrop_illustration[0] = '\0';
    backdrop_sprite_type[0] = '\0';
    backdrop_sprite_x = backdrop_sprite_y = backdrop_sprite_w = backdrop_sprite_h = 0;
}

/* ---------- generic screens (reuse ui_show_scene via the scratch scene) ---------- */

int show_choice(const char *text, int count, const char *const *labels) {
    struct scene *s = scene_scratch();

    snprintf(s->illustration, sizeof(s->illustration), "%s", backdrop_illustration);
    snprintf(s->sprite_type, sizeof(s->sprite_type), "%s", backdrop_sprite_type);
    s->sprite_x = backdrop_sprite_x;  s->sprite_y = backdrop_sprite_y;
    s->sprite_w = backdrop_sprite_w;  s->sprite_h = backdrop_sprite_h;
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

static void battle_round(const struct enemy *e, int *ehp, int action, char *log, size_t n) {
    int p, r, roll;

    switch (action) {
    case ACT_ATTACK:
        p = protagonist.body + dice(6);
        r = e->skill + dice(6);
        if (p > r) {
            *ehp -= PLAYER_DAMAGE;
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
            *ehp -= 1;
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
            *ehp -= PLAYER_DAMAGE * 2;
            snprintf(log, n, "Lucky! A perfect hit for %d.  (rolled %d, luck %d)", PLAYER_DAMAGE * 2, roll, protagonist.luck);
        } else {
            hurt_player(e->damage + 1);
            snprintf(log, n, "Luck fails. %s hits you for %d.  (rolled %d, luck %d)", e->name, e->damage + 1, roll, protagonist.luck);
        }
        break;
    }
    if (*ehp < 0) { *ehp = 0; }
}

/* ---------- full battle ---------- */

int battle_run(int si) {
    if (lose_next_battle == 1) { var_log("s", "Forced battle lost."); lose_next_battle = 0; return 0; }
    if (win_next_battle == 1)  { var_log("s", "Forced battle won.");  win_next_battle  = 0; return 1; }
    if (win_all == 1) { var_log("s", "Forced battle won."); return 1; }
    backdrop_set(&scenes[si]);
    static const char *const actions[3] = { "Attack", "Defend and counter", "Gamble on luck" };
    const char *fight_btn[1] = { "Fight!" };
    const struct enemy *e;
    char intro[321], win_id[11], text[321], log[200];
    int eidx, ehp, c;

    snprintf(intro, sizeof(intro), "%s", scenes[si].scene_text);
    snprintf(win_id, sizeof(win_id), "%s", scenes[si].win_target_id);
    eidx = scenes[si].is_enemy;

    if (eidx < 0 || eidx >= ENEMY_COUNT) {
        var_log("ss", "battle_run(): bad enemy index in scene", scenes[si].id);
        snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", win_id);
        backdrop_clear();
        return 1;
    }

    e = &enemies[eidx];
    ehp = e->hp;
    log[0] = '\0';
    var_log("ssd", "battle start:", e->name, ehp);

    if (show_choice(intro, 1, fight_btn) < 0) { return -1; }

    while (ehp > 0 && protagonist.health > 0) {
        snprintf(text, sizeof(text), "%s   HP %d/%d\n\n%s", e->name, ehp, e->hp,
                 log[0] ? log : "Choose your move.");
        c = show_choice(text, 3, actions);
        if (c < 0) { return -1; }
        battle_round(e, &ehp, c, log, sizeof(log));
        var_log("sdd", log, ehp, protagonist.health);
    }

    if (ehp <= 0) {
        snprintf(text, sizeof(text), "%s\n\n%s is down.", log, e->name);
        snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", win_id);
        if (show_message(text, "Continue") < 0) { return -1; }
        /* show_message restores selected_scene_id to what we just set */
        backdrop_clear();
        return 1;
    }

    snprintf(text, sizeof(text), "%s\n\nYour strength gives out. Everything goes dark.", log);
    snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", GAMEOVER_SCENE_ID);
    if (show_message(text, "Continue") < 0) { return -1; }
    backdrop_clear();
    return 0;
}
