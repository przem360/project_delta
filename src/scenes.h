#ifndef SCENES_H
#define SCENES_H

/* One constant per Twine variable ($flag_x / $reputation.x / $stats.x).
 * Keep this list in sync by hand as scenes are ported from Twine. */
enum {
    FLAG_REPUTATION_TRACKRATS = 0,
    FLAG_COMMUNE_WARNED,
    FLAG_REPUTATION_SYNDICATE,
    FLAG_RIVALTEAM_KNOWN,
    FLAG_SOAKED,
    FLAG_CLINIC_LEAD,
    FLAG_CLINIC_THREATENED,
    FLAG_RIVAL_HINT,
    FLAG_OFFICE_LORE,
    FLAG_TRAIN_CONFIRMED,
    FLAG_ENGINEER_WARY,
    FLAG_ATTACKED_ENGINEER,
    FLAG_ENGINEER_HOSTILE,
    FLAG_TASK_ENGINE_DONE,
    FLAG_TASK_CONTROL_DONE,
    FLAG_TASK_CARGO_DONE,
    FLAG_TRAIN_TASKS_DONE,

    STORY_FLAG_COUNT
};

/*     SCENES STRUCTUR
       --------------- 
*/
#define MAX_ACTIONS 4
#define AMOUNT_OF_SCENES 81   /* 80 story scenes + 1 scratch scene */
#define SCRATCH_SCENE_ID "_tmp"
 
struct scene {
    char id[11];               /* string id, matches Twine passage id */
    int  zone;                 /* 1-3 */
    char name[33];
    char illustration[11];     /* filename w/o extension, always .png */
 
    /* Sprite overlay (SDL only; ignored by ncurses/stdio) */
    char sprite_type[21];      /* e.g. "standing_back"; empty = no sprite */
    int  sprite_x;
    int  sprite_y;
    int  sprite_w;             /* 0 = use PNG's native width */
    int  sprite_h;             /* 0 = use PNG's native height */
 
    /* Text alteration mechanisms - exactly ONE active per scene by convention */
    int  skill_check;              /* 0 = none, else difficulty */
    char skill_check_type;         /* b/p/s/t/l */
    int  alteration_flag_index;    /* -1 = unused, else index into story_variables[] */
    int  altering_object_index;    /* -1 = unused, else index into objects[] */
 
    char scene_text[321];
    char scene_text_alt[321];
    char actions[MAX_ACTIONS][111];
    char actions_alt[MAX_ACTIONS][111];
    char actions_target_ids[MAX_ACTIONS][11];
    char actions_target_ids_alt[MAX_ACTIONS][11];
 
    /* Side effect applied on entering this scene (optional) */
    int  index_of_value_to_alter;  /* -1 = none, else index into story_variables[] */
    int  new_value;
    int  restore_variant;          /* 1 = protagonist.variant is set back to 'd' on entry (default 0) */
 
    /* Combat */
    int  is_enemy;              /* -1 = no enemy, else index into enemies[] */
    char win_target_id[11];     /* losing always goes to GAMEOVER_SCENE_ID */
 
    /* Loot */
    int  found;                 /* -1 = nothing, else index into objects[] granted on entry */
};
 
extern struct scene scenes[AMOUNT_OF_SCENES];

int get_scene_index_by_id(const char *sid);
int count_actions(const struct scene *scene, int force_alt);
struct scene *scene_scratch(void); /* blank, reusable scene for battle/message screens */
char scene_needs_test(const char *sid);
int scene_test_difficulty(const char *sid);


#endif /* STORY_FLAGS_H */
