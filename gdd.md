# Delta — Game Design Document (v2, engine-focused)

## 1. Overview

Delta is a text-based adventure game in the Choose-Your-Own-Adventure style, written from scratch in C. The game was originally drafted in Twine as a **content design tool only** — Twine has no other role in the finished product. All scenes are hand-ported from the Twine project into C structures.

Two modes: **Exploration** (read description, pick from up to 4 actions) and **Combat** (automatic stat/dice-based exchanges against an enemy).

---

## 2. Data Model

### 2.1 Story flags

```c
// story_flags.h — generated/maintained by hand alongside content porting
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

int story_variables[STORY_FLAG_COUNT] = { 0 }; // stats (e.g. $stats.perception) live on the player struct, not here
```

Using named constants instead of raw indices avoids off-by-one bugs as flags are added/removed during content porting.

### 2.2 Player

```c
typedef struct {
    char name[33];
    int  health;
    int  max_health;
    int  body;
    int  perception;
    int  streetwise;
    int  tech;
    int  luck;
    int  current_scene; // index into scenes[]
    int  inventory[MAX_OBJECTS]; // 1 = owned, 0 = not owned
} player_t;
```

> **Awaiting input:** exact stat ranges/starting values from the Twine project.

### 2.3 Objects (inventory items)

```c
typedef struct {
    char name[33];
} object_t;
// Ownership tracked in player_t.inventory[], indexed by position in objects[] array.
```

Kept intentionally minimal (name only, binary owned/not-owned) per your confirmation.

### 2.4 Enemies

```c
typedef struct {
    char name[33];
    int  attack;
    int  defense;
    int  health;
} enemy_t;
```

### 2.5 Scene

```c
#define GAMEOVER_SCENE_ID "gameover" // single global losing destination

struct scene {
    char id[11];              // string id, matches Twine passage id
    int  zone;                // 1–3
    int  sprite_type;         // used when layering character sprite over background
    char name[33];
    char illustration[11];    // filename w/o extension, always .png

    // --- Text alteration mechanisms ---
    // NOTE: exactly ONE of the following three should be active per scene
    // (enforced by convention during content porting, not at runtime).
    int  skill_check;              // 0 = none, else difficulty
    char skill_check_type;         // b/p/s/t/l
    int  alteration_flag_index;    // -1 = unused, else index into story_variables[]
    int  altering_object_index;    // -1 = unused, else index into objects[]

    char scene_text[321];
    char scene_text_alt[321];      // shown on: skill check failure, OR flag > 0, OR object owned
    char actions[4][111];
    char actions_alt[4][111];
    char actions_target_ids[4][11];
    char actions_target_ids_alt[4][11];

    // --- Side effect on entering this scene (optional) ---
    int  index_of_value_to_alter;  // -1 = none, else index into story_variables[]
    int  new_value;                // value to write into story_variables[index_of_value_to_alter]

    // --- Combat ---
    int  is_enemy;          // -1 = no enemy, else index into enemies[]
    char win_target_id[11]; // scene to go to after winning combat here
                             // losing always goes to GAMEOVER_SCENE_ID

    // --- Loot ---
    int  found;              // -1 = nothing, else index into objects[] granted on entry
};
```

### 2.6 Lookup

```c
int get_scene_index_by_id(const char *sid) {
    int i;
    for (i = 0; i < AMOUNT_OF_SCENES; i++) {
        if (strcmp(scenes[i].id, sid) == 0) return i;
    }
    return -1;
}
```

---

## 3. Core Engine Behavior

`display_current_scene(const char *sid)`:

1. Look up scene by id.
2. Determine which text/actions variant to show, checking in this order (only one should apply per scene, per the porting convention):
   - If `skill_check > 0`: run the check (see §4); show `scene_text`/`actions` on success, `scene_text_alt`/`actions_alt` on failure.
   - Else if `alteration_flag_index > -1` and `story_variables[alteration_flag_index] > 0`: show alt.
   - Else if `altering_object_index > -1` and player owns that object: show alt.
   - Else: show base text/actions.
3. If `index_of_value_to_alter > -1`: write `new_value` into `story_variables[index_of_value_to_alter]`.
4. If `found > -1`: grant that object to the player.
5. If `is_enemy > -1`: enter Combat (§4) instead of presenting action choices; on win, proceed to `win_target_id`; on loss, proceed to `GAMEOVER_SCENE_ID`.
6. Otherwise, present actions and wait for player input; on choice, recurse with the corresponding `actions_target_ids[n]`.

This function must only reference game data/logic — no direct printf/ncurses/SDL calls. Each frontend (stdio, ncurses, SDL) implements its own thin rendering layer that calls into this shared core.

---

## 4. Skill Checks & Combat

**Skill check:** roll `dice(20)` (or similar range — TBD), add the relevant player stat (per `skill_check_type`), compare against `skill_check` difficulty. Success/failure selects base vs. alt text as above.

**Combat (assumption — please confirm):** automatic, no per-round player choice. Each round:
- Player rolls `dice(N) + body` vs enemy `defense` → hit or miss; on hit, enemy `health -= (player attack contribution)`.
- Enemy rolls `dice(N) + attack` vs player `defense` (or relevant stat) → hit or miss; on hit, player `health -= enemy attack`.
- Repeat until one side's health ≤ 0.
- Win → `win_target_id`. Lose → `GAMEOVER_SCENE_ID`, and per your answer, the game restarts from the beginning (no save/retry in v1).

---

## 5. Deferred to post-v1

- **Save/load** game state (progress, flags, inventory, stats). Noted here so the engine's core data structures aren't accidentally designed in a way that makes this hard to retrofit later (e.g. keep all mutable state in `player_t` + `story_variables`, not scattered globals).

---

## 6. UI / Frontends

Three presentation modes, two build targets:

| Binary | Modes available | Switch |
|---|---|---|
| SDL build | SDL graphical + stdio text | `--force-txt` at launch forces stdio |
| ncurses build | ncurses TUI + stdio text | `--force-txt` at launch forces stdio |

**Dependencies (confirmed acceptable):** SDL 1.2 + SDL_image (PNG loading) + SDL_ttf (font `cc.yal.6w4.ttf`) for the SDL build.

**SDL layout:** top-left illustration (320×240 PNG, `placeholder.png` on load failure), top-right zone/scene name/stats, bottom half scrollable scene text + actions. Sprite layering: character sprite (from `character.cfg` folder) composited over background using `sprite_type` to select positioning/pose — **needs a concrete spec** (sprite sheet layout, anchor point, z-order) before implementation.

**ncurses:** configurable text column count via `settings.cfg`.

**stdio:** plain `printf`/`fgets` fallback, always available underneath both builds.

**Input:** keyboard (configurable keys in `settings.cfg`: up/down/left/right/ok/cancel/quit) plus optional joypad in SDL build (hardcoded mapping is fine for v1).

---

## 7. Config Files

Plain `key=value` text files, one entry per line:

**character.cfg**
```
name=Kara
folder=sprites/kara
```

**settings.cfg**
```
key_up=w
key_down=s
key_left=a
key_right=d
key_ok=return
key_cancel=escape
key_quit=q
joypad_enabled=1
ncurses_columns=80
log=1
```

---

## 8. Content Pipeline

Scenes are hand-typed into C from the Twine export. Recommended conventions to reduce errors during manual porting:
- Keep Twine's passage IDs as the C `id` strings (no renumbering) so cross-referencing the original project stays easy.
- Maintain `story_flags.h` (enum, §2.1) by hand alongside the Twine variable list, one constant per `$flag_x` / `$reputation.x` variable.
- Enforce "one alteration mechanism per scene" (§2.5) manually during porting; if a Twine passage genuinely needs more than one, split it into two scenes with a trivial pass-through link.

---

## 9. Open Items (need your input before implementation starts)

1. Exact player stat ranges/starting values (you mentioned you have these from Twine).
2. Confirm or correct the combat model in §4 — is it really round-based with attack/defense/health, or something else?
3. `dice(N)` range for skill checks and combat (e.g. d20? d6?).
4. Sprite layering spec for SDL (sheet layout, positions per `sprite_type`).
5. Total scene count (`AMOUNT_OF_SCENES`) and a spot-check that `scene_text[321]` / `actions[4][111]` are large enough for your longest actual passages.
6. Enemy roster — list of enemies with attack/defense/health values.
7. Object/item roster — list of item names.