#include <stdio.h>
#include <string.h>
#include "character.h"
#include "settings.h"
#include "log.h"
#include "globals.h"
#include "ui.h"
#include "scenes.h"
#include "battle.h"
#include "helpers.h"

int fallback_mode = 0;

int lose_next_battle = 0;
int win_next_battle  = 0;
int win_all          = 0;
int force_shield_on  = 0;
int force_shield_off = 0;

char selected_scene_id[11] = "";
const char *start_scene = "g09";


/* Effects applied on entering a scene. */
static void apply_scene_effects(const struct scene *sc) {
    /* Save-point scenes restore health */
    if (sc->save_point) {
        protagonist.health = protagonist.max_health;
    }
    /* Scenes flagged with restore_variant give the shield back */
    if (sc->restore_variant) {
        protagonist.variant = 'd';
    }
}

/* Records that the player is leaving scene `idx`.
 * 1 = left, 2 = left after passing its skill check. Never lowers an existing value. */
static void mark_visited(int idx, int skill_passed) {
    int v = skill_passed ? 2 : 1;
    if (v > scenes[idx].visited) { scenes[idx].visited = v; }
}

int game_loop(void) {
    char previous_scene_id[11] = "";
    char current_scene_id[11];
    int idx;
    int force_alt;
    char required_test;
    int result;
    int skip_effects = 0;   /* set when re-entering a scene after the shield was lost */

    while (1) {
        var_log("ss","Scene:", selected_scene_id);
        idx = get_scene_index_by_id(selected_scene_id);
        if (idx < 0) {
            var_log("ss", "game_loop(): unknown scene id:", selected_scene_id);
            break;
        }
        snprintf(current_scene_id, sizeof(current_scene_id), "%s", selected_scene_id);

        if (!skip_effects) { apply_scene_effects(&scenes[idx]); }
        skip_effects = 0;

        /* Battle scene: the battle module shows it and picks the next scene */
        if (scenes[idx].is_enemy >= 0) {
            if (battle_run(idx) < 0) { break; }

            /* Lost = next scene is not the win target */
            if (strcmp(selected_scene_id, scenes[idx].win_target_id) != 0 &&
                protagonist.variant == 'd' && previous_scene_id[0] != '\0') {
                protagonist.variant = 'n';
                snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", previous_scene_id);
                skip_effects = 1;
                show_message("Your shield shatters, but you escape the fight.", "Continue");
            }
            /* else: variant 'n' -> keep the original target (game over scene) */

            mark_visited(idx, 0);
            snprintf(previous_scene_id, sizeof(previous_scene_id), "%s", current_scene_id);
            continue;
        }

        /* Skill test decides standard vs ALT version */
        force_alt = 0;
        required_test = scene_needs_test(current_scene_id);
        if (required_test != 'n') {
            if (scenes[idx].visited == 2) { force_alt = 1; }   /* passed on an earlier visit: no re-roll */
            else if (check_skills(required_test, scene_test_difficulty(current_scene_id))) { force_alt = 1; }
        }

        /* Ending scene (no actions): show it, then finish the game. */
        if (count_actions(&scenes[idx], force_alt) == 0) {
            char end_text[SCENE_FULL_TEXT_LEN];
            scene_full_text(&scenes[idx], force_alt, end_text, sizeof(end_text));
            show_message(end_text, "Exit");
            mark_visited(idx, force_alt);
            break;
        }

        result = ui_show_scene(current_scene_id, force_alt);
        if (result < 0) { break; }   /* player quit */

        mark_visited(idx, force_alt);   /* force_alt is 1 only when this scene's skill check is passed */

        snprintf(previous_scene_id, sizeof(previous_scene_id), "%s", current_scene_id);
    }
    return 0;
}

int main(int argc, char *argv[]) {
    var_log("ssss", GAME_TITLE, "version:", GAME_VERSION, "started.");
    // check argument
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--force-txt") == 0 || strcmp(argv[i], "-t") == 0) { fallback_mode = 1; }
        if (strcmp(argv[i], "--lose-next-battle") == 0) { lose_next_battle = 1; }
        if (strcmp(argv[i], "--win-next-battle") == 0)  { win_next_battle  = 1; }
        if (strcmp(argv[i], "--win-all") == 0)          { win_all          = 1; }
        if (strcmp(argv[i], "--force-shield-on") == 0)  { force_shield_on  = 1; }
        if (strcmp(argv[i], "--force-shield-off") == 0) { force_shield_off = 1; }
        if (strncmp(argv[i], "--start-in=", 11) == 0)   { start_scene = argv[i] + 11; }
    }

    if (get_scene_index_by_id(start_scene) < 0) {
        fprintf(stderr, "Unknown scene id: '%s'\n", start_scene);
        return 1;
    }

    if (ui_init() != 0) {
        fprintf(stderr, "Critical error: Could not load an interface.\n");
        var_log("s","Critical error: Could not load an interface.\n");
        return 1;
    }
    settings_load(SETTINGS_FILENAME);
    log_set_enabled(settings.log);
    dice_seed();
    battle_init();
    character_create_new("Chris", "gfx/sprites");
    snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", start_scene);
    game_loop();
    // ui_show_scene("g09");
    ui_close();
    return 0;
}
