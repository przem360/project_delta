# Project Delta: Missing Features and Ideas

A scratchpad for things the game does not have yet. Some of these will be implemented, some will be dropped. Move items between sections or tick them off as decisions are made.

Legend: `[ ]` open, `[x]` done, `[~]` dropped

---

## 1. Most important things

### 1.1 Story flags audit

Review the `enum` in `scenes.h` (`FLAG_REPUTATION_TRACKRATS` ... `FLAG_TRAIN_TASKS_DONE`, `STORY_FLAG_COUNT`).

Findings from the current code:

- The enum is **only defined, never used**. No `.c` file reads or writes a flag.
- There is no `story_variables[]` array anywhere. In `character.h` it is commented out ("story variables are part of game data, not character").
- The scene fields meant to drive flags are present but never used: `alteration_flag_index`, `index_of_value_to_alter`, `new_value`. Every scene sets them to `-1` / `0`, and the UI and game loop ignore them.
- Same for `altering_object_index`, `is_enemy` and `found` (objects, enemies, loot).
- Flags are not saved: `character_save()` writes stats and inventory only.

Questions to decide:

- [ ] Do we want flags at all, or is the story simple enough to do without them?
- [ ] If yes: where do they live (global array in game state), and are they saved and loaded with the character?
- [ ] Implement "side effect on entering a scene" (`index_of_value_to_alter` / `new_value`) in `game_loop()`.
- [ ] Implement flag-based text/action alteration (`alteration_flag_index`), or drop that mechanism.
- [ ] Decide whether the alteration mechanisms stay "exactly one per scene" (skill check **or** flag **or** object).

Where each flag would probably be used (my guesses from the scene texts, please correct against the Twine source):

| Flag | Likely meaning / scenes |
|------|-------------------------|
| `FLAG_REPUTATION_TRACKRATS` | Earned with the Track Rats (g07). Would unlock the free pass at the Clinic guard (g20) and the token option at the doctor (g23, g24). |
| `FLAG_COMMUNE_WARNED` | Commons turn hostile after the blunt answer (g19). Unclear, needs confirmation. |
| `FLAG_REPUTATION_SYNDICATE` | No scene refers to a Syndicate. May be obsolete. |
| `FLAG_RIVALTEAM_KNOWN` / `FLAG_RIVAL_HINT` | Rival retrieval team (g38 to g41). Currently unreachable, see 1.2. |
| `FLAG_SOAKED` | Fell into the water (g16). |
| `FLAG_CLINIC_LEAD` / `FLAG_CLINIC_THREATENED` | Learned about the old line (g32); threatened the doctor (g34). |
| `FLAG_OFFICE_LORE` | Read the maintenance logs (g36, g37). |
| `FLAG_TRAIN_CONFIRMED` | Learned the train is real (g37, g53). |
| `FLAG_ENGINEER_WARY` / `FLAG_ATTACKED_ENGINEER` / `FLAG_ENGINEER_HOSTILE` | Engineer branch (g57, g58, g60, g61). |
| `FLAG_TASK_ENGINE_DONE` / `_CONTROL_DONE` / `_CARGO_DONE` / `FLAG_TRAIN_TASKS_DONE` | Train repair (g74 to g77, g79, g76). `FLAG_TRAIN_TASKS_DONE` should gate the departure in g73. |

Gameplay consequences of having no flags today:

- The player can board the train (g72 to g73 to g81) without doing any of the three repair tasks.
- The Trackrat token is never actually obtained, yet g23 offers to hand it over.
- Both options in g20 lead to g27, so there is no real check.
- Scenes g61, g64 and g65 and the Engineer branch cannot react to what the player did earlier.

### 1.2 Scene audit: unused and obsolete scenes

Reachability checked by following all `actions_target_ids` (and `_alt`) from the start scene `g09`.

**Unreachable scenes (nothing links to them):**

- [ ] `g38` Rival Retrieval Team
- [ ] `g39` Rival Team, Avoid
- [ ] `g40` Rival Team, Confront (fight)
- [ ] `g41` Rival Team, Probe
- [ ] `g78` Engine Repair Failure
- [ ] `g80` Control Repair Failure

Decide for each: link it into the story (the rival team probably belongs between the Clinic/Shrine and the Access Shaft `g42`) or delete it.

**Placeholder "pick the outcome yourself" scenes.**
These offer buttons such as "Win the fight" / "Lose the fight" or "Hacked" / "Failed". They only exist because real battles and skill checks were not implemented. Once those work, each of them should be replaced by a proper mechanism or merged into a neighbouring scene.

Fights (use `win_target_id`, to be replaced by real battles):

- [ ] `g06` Battle the Gatekeeper
- [ ] `g30` Clinic Laboratory Fight
- [ ] `g40` Rival Team, Confront
- [ ] `g47` Substation Drone
- [ ] `g50` Blow Hinges
- [ ] `g54` Tunnel Attack
- [ ] `g58` Engineer, Demand
- [ ] `g76` Cargo Cars

Skill-test outcomes (to be replaced by `skill_check` plus `_alt` text and actions):

- [ ] `g12` Flood Control Chamber, with outcomes `g15` / `g16`
- [ ] `g46` Drone Stealth (slip past or fight)
- [ ] `g49` Hack Gate, with outcomes `g51` / `g52`
- [ ] `g25` Clinic Favor (open the access panel)
- [ ] `g74` / `g75` Engine and Control repairs, whose outcomes `g77` / `g79` are always taken today, and failures `g78` / `g80` never are
- [ ] `g36` Maintenance Cabinet (force the cabinet)
- [ ] `g20` Clinic Access Check (both actions go to `g27`)
- [ ] `g10` Negotiate with Gatekeeper is already a real test (`skill_check = 3`, type `s`), but its fail path and the "Go back" label should be double-checked.

Note: with the current `_alt` mechanism a test only changes the text and the actions of the *same* scene. Scenes whose only job is "show the result of a test" can often be merged with the scene that triggers it.

### 1.3 Illustrations

Current status: 14 unique illustrations done (some are re-used). Scenes `g02` to `g20` are covered.

- [ ] Illustrate the remaining scenes (`g21` to `g81`)
- [ ] Decide which scenes share an illustration (Save Points, endings, the Commons, repeated Clinic rooms, ...)
- [ ] Add the filename to `.illustration` in each scene (max 10 characters, no extension; the file lives in `illustrations/<name>.png`)

### 1.4 Character sprites for Chris

Only the **back view** is done, in both variants: `n` (no shield) and `d` (default shield).

- [ ] Export all remaining sprites from `alice_spritesheet.kra`
- [ ] Optimise them for the game (the originals are big; crop, resize, trim transparent areas, reduce colours if useful)
- [ ] Settle on a sprite naming convention, e.g. `sprites/<folder>/<sprite_type>_<variant>.png`, matching `sprite_type` in the scene struct
- [ ] Implement drawing sprites in the SDL UI. The scene fields `sprite_type`, `sprite_x`, `sprite_y`, `sprite_w`, `sprite_h` exist, but `ui_sdl.c` does not draw them yet.
- [ ] NPC sprites (gatekeeper, Track Rats, doctor, Engineer, the woman, the rival team, the drone, ...)

### 1.5 Forcing the shield variant per scene

Some scenes need Chris drawn in a specific shield variant, regardless of the real state in `protagonist.variant`.

Proposal: add `char force_variant;` to `struct scene`:

| Value | Meaning |
|-------|---------|
| `'\0'` (0) | Do not force, use `protagonist.variant` |
| `'n'` | Force "no shield" |
| `'d'` | Force "default shield" |
| any other char | Reserved for future variants |

Why a char with `'\0'` as "off": variants are already single characters in `struct player_character`, so any future variant works without code changes. Because designated initializers zero-fill omitted fields, **existing scenes need no edits**; only scenes that want to force something set `.force_variant = 'd'`.

- [ ] Add the field to `struct scene`
- [ ] In the SDL sprite drawing: `v = scene->force_variant ? scene->force_variant : protagonist.variant;`
- [ ] Fall back gracefully if a sprite for the requested variant does not exist

---

## 2. Things for later

### GUI

- [ ] Frames around the UI: one frame around the scene text, one around all the actions
- [ ] GUI settings in `settings.cfg`: font sizes and colours
- [ ] Create 2x sized illustrations and sprites; let the player pick the UI scale in `settings.cfg` or with a command line argument
- [ ] Allow even larger scaling (4x, 8x) with nearest-neighbour scaling, so pixel art stays sharp

### Gameplay systems (they appear in the data structures but are not implemented yet)

- [ ] Real skill checks (currently `check_skills()` in `main.c` always passes)
- [ ] Real combat (`is_enemy`, `win_target_id`; losing goes to `g08`)
- [ ] Inventory and loot (`MAX_INVENTORY`, `found`, `altering_object_index`)
- [ ] Saving and loading the game (`character_save()` / `character_load()` exist but are not called anywhere, and the current scene and flags would need saving too)
- [ ] Save points: scenes `g31` and `g45` are named "Save Point" but do not save anything yet
- [ ] Health loss and recovery (resting at the save points could restore HP)

---

## 3. Things for much later

- [ ] MS-DOS port. SDL 1.2 exists for DOS, so it might not be far off.
- [ ] Wild idea: Sega Mega Drive / Genesis port
- [ ] Turn the game into a simple engine: load scenes, characters and flags from JSON instead of hard-coded C structures
- [ ] Web build (WebAssembly)
- [ ] Web build generated from the Twine project
- [ ] Playable game book as EPUB (from Twine)
- [ ] Printable game book as PDF (from Twine)
- [ ] Expand the world: bigger metro tunnels with more battles and more NPCs

---

## 4. Bugs and clean-up noticed while reviewing

Not feature ideas, but worth fixing soon.

- [ ] **`game_loop()` in `main.c` and `scene_needs_test()` disagree.** `scene_needs_test()` returns `'n'` when no test is needed, but `game_loop()` compares with `'z'`. Result: every ordinary scene goes through the "test" branch, passes automatically and sets `force_alt = 1`, so alt text (empty in most scenes) is shown. Pick one value for "no test" and use it in both places.
- [ ] `force_alt` in `game_loop()` is set to 1 on a passed test and **never reset to 0**, so it leaks into following scenes. Reset it at the start of every iteration.
- [ ] `scene_needs_test()` and `scene_test_difficulty()` do not handle `get_scene_index_by_id()` returning `-1` (unknown scene id).
- [ ] `ui_txt.c`: the selected scene id is always taken from `actions_target_ids`, even when the alt version is shown (`actions_target_ids_alt` should be used).
- [ ] `ui_txt.c`: `get_action_number(4)` accepts `0` to `4`, but action `0` leads to index `-1`. It should accept `1` to the number of visible actions.
- [ ] `ui_sdl.c`: the window title is still "ASCII Fantasy Tactics"; it should be "Project Delta".
- [ ] `scenes.h`: scene text buffers are 321 characters; keep an eye on this when writing longer descriptions (the compiler silently truncates nothing, it will warn or fail on literals that are too long).
- [ ] `g38` has a trailing comma in its `.actions` list (`"Ask who they work for", "",`). It is legal C but inconsistent with the other scenes.
- [ ] `scenes_tmp.c` is an older copy of `scenes.c`. Remove it from the project when no longer needed.
- [ ] `AMOUNT_OF_SCENES` must be updated by hand whenever scenes are added or removed (currently 80).
