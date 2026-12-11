#include <stdio.h>
#include "log.h"
#include "scenes.h"
#include "globals.h"
#include "character.h"

int get_action_number(int a_max)
{
    int value;
    int result;
    int ch;

    while (1)
    {
        printf("Choose action (1-%d): ", a_max);
        result = scanf("%d", &value);
        if (result == EOF) { return -1;   /* stdin closed: treat as "player quit" */ }
        if (result != 1)
            {
                printf("Invalid input. Please enter a number.\n");
                while ((ch = getchar()) != '\n' && ch != EOF){} // Clear invalid input
                continue;
            }
        /* Clear remaining characters on the line */
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            if (ch != ' ' && ch != '\t')
            {
                printf("Invalid input. Please enter a single number.\n");
                while ((ch = getchar()) != '\n' && ch != EOF){}
                result = 0;
                break;
            }
        }

        if (result != 1) { continue; }
        if (value < 1 || value > a_max)
        {
            printf("Number out of range. Please enter a value between 1 and %d.\n", a_max);
            continue;
        }

        return value;
    }
}

int ui_txt_init(void) {
    var_log("s","ui_init(): using txt fallback.");
    return 0;
}

int ui_txt_show_scene(const char *sid, int force_alt) {
    int current_scene_index;
    int selected_action;
    int count;
    int i;
    const struct scene *sc;
    char full_text[SCENE_FULL_TEXT_LEN];

    current_scene_index = get_scene_index_by_id(sid);
    if (current_scene_index < 0) { return -1; }
    sc = &scenes[current_scene_index];
    count = count_actions(sc, force_alt);
    if (count == 0) { return -1; }

    printf("\033[2J\033[H"); /* clear screen */

    printf("\n============================================================\n");
    printf("%-32s HP: %d/%d\n\n", protagonist.name, protagonist.health, protagonist.max_health);
    scene_full_text(sc, force_alt, full_text, sizeof(full_text));
    printf("%s\n\n", full_text);
    printf("------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, force_alt <= 0 ? sc->actions[i] : sc->actions_alt[i]);
    }
    printf("============================================================\n");

    selected_action = get_action_number(count);

    if (force_alt <= 0) {
        var_log("sdss", "User selected action number ", selected_action, ": ", sc->actions_target_ids[selected_action - 1]);
        snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", sc->actions_target_ids[selected_action - 1]);
    } else {
        var_log("sdss", "[ALT] User selected action number ", selected_action, ": ", sc->actions_target_ids_alt[selected_action - 1]);
        snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", sc->actions_target_ids_alt[selected_action - 1]);
    }
    return selected_action;
}

void ui_txt_close(void) {
    var_log("s","Closing UI (txt).\n");
}
