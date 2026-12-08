# Project Delta: Missing Features and Ideas

A scratchpad for things the game does not have yet. Some of these will be implemented, some will be dropped. Move items between sections or tick them off as decisions are made.

Legend: `[ ]` open, `[x]` done, `[~]` dropped

Last audit: based on the current `main.c`, `scenes.c` and `scenes.h`. I have not seen `battle.h`/`battle.c`, the UI files in their current state, or the current `check_skills()`, so items that depend on them are marked "verify".

---

## 1. Most important things

### 1.1 Story flags audit

Review the `enum` in `scenes.h` (`FLAG_REPUTATION_TRACKRATS` ... `FLAG_TRAIN_TASKS_DONE`, `STORY_FLAG_COUNT`).

Findings from the current code:

- The enum is **still only defined, never used**. No `.c` file reads or writes a flag, and there is no `story_variables[]` array.
- `apply_scene_effects()` in `main.c` does only two things: it heals the player in scenes whose name starts with "Save Point", and it sets `protagonist.variant = 'd'` when `restore_variant` is set. It ignores `alteration_flag_index`, `index_of_value_to_alter` and `new_value`.
- In `scenes.c` all 80 scenes still have `alteration_flag_index = -1`, `altering_object_index = -1`, `index_of_value_to_alter = -1`, and `found = -1`. No scene uses these mechanisms.
- `restore_variant` exists in `scenes.h` and is handled in `main.c`, but **no scene sets it**, so the shield is never given back (apart from the initial state).
- Flags are not saved: `character_save()` writes stats and inventory only, and nothing calls it yet.

Questions to decide:

- [ ] Do we want flags at all, or is the story simple enough to do without them?
- [ ] If yes: where do they live (global array in game state), and are they saved and loaded with the character?
- [ ] Extend `apply_scene_effects()` to handle `index_of_value_to_alter` / `new_value`.
- [ ] Implement flag-based text/action alteration (`alteration_flag_index`), or drop that mechanism.
- [ ] Decide whether the alteration mechanisms stay "exactly one per scene" (skill check **or** flag **or** object).
- [ ] Replace the name-based "Save Point" check with a proper field (the code comment already says so), for example `heal` or a general "effects" field.
- [ ] Set `restore_variant = 1` in the scenes where the shield should come back (which ones? maybe the save points or a shop/NPC scene).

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

Reachability checked by following all `actions_target_ids` (and `_alt`) from the start scene `g09`. All targets point to existing scenes (no dangling ids).

**Unreachable scenes (nothing links to them), unchanged since the last audit:**

- [ ] `g38` Rival Retrieval Team
- [ ] `g39` Rival Team, Avoid
- [ ] `g40` Rival Team, Confront (fight)
- [ ] `g41` Rival Team, Probe
- [ ] `g78` Engine Repair Failure
- [ ] `g80` Control Repair Failure

Decide for each: link it into the story (the rival team probably belongs between the Clinic/Shrine and the Access Shaft `g42`) or delete it.

**Placeholder scenes still present in `scenes.c`.**

- [ ] `g21` (Fisherman) and `g22` (Mother) still contain `PLACEHOLDER:` text.

**Fight scenes.** All eight now have an `is_enemy` index (0 to 7), so the battle system has data for them. Their data still contains the old "Win the fight" / "Lose the fight" buttons, and `win_target_id` decides the outcome in `game_loop()`:

- [ ] Verify how `battle.c` and the UIs use these scenes. If the real battle replaces the two buttons, the labels in the data are now only fallback text and could be cleaned up.
- Fight scenes: `g06` Gatekeeper, `g30` Clinic Laboratory, `g40` Rival Team (unreachable), `g47` Substation Drone, `g50` Blow Hinges, `g54` Tunnel Attack, `g58` Engineer, `g76` Cargo Cars.
- [ ] `g50`, `g54` and `g76` use "encounter" wording and have no obvious enemy described in the text; check that the enemy names and text match.

**Skill tests.** Only **one** scene has a real test: `g10` (`skill_check = 3`, type `s`). The rest are still "pick the outcome yourself" scenes and should be converted to `skill_check` plus `_alt` text and actions, or merged with neighbours:

- [ ] `g12` Flood Control Chamber ("Cross successfully" / "Fall into the water") with outcomes `g15` / `g16`
- [ ] `g46` Drone Stealth (slip past or fight)
- [ ] `g49` Hack Gate ("Hacked" / "Failed") with outcomes `g51` / `g52`
- [ ] `g25` Clinic Favor (open the access panel)
- [ ] `g74` / `g75` Engine and Control repairs: they always lead to the success scenes `g77` / `g79`, and the failure scenes `g78` / `g80` are never reached
- [ ] `g36` Maintenance Cabinet (force the cabinet)
- [ ] `g20` Clinic Access Check (both actions go to `g27`)
- [ ] `g10` Negotiate with Gatekeeper: the standard version has one action "Go back" leading to the fight `g06`, the alt version has "Go" leading to `g07`. Works, but the label "Go back" for starting a fight is odd.
- [ ] Verify `check_skills()` (not in the files I have). If it still always returns success, every test passes.

Note: with the current `_alt` mechanism a test only changes the text and the actions of the *same* scene. Scenes whose only job is "show the result of a test" can often be merged with the scene that triggers it.

### 1.3 Illustrations

Current status from `scenes.c`: 14 unique illustrations, used by `g02` to `g19`. Some are re-used: `g12` is shared by `g13` and `g15`, `g17` by `g16`, and `g18` by `g19`. There are also `g04_fight` (for `g06`) and `g04_neg` (for `g10`).

- [ ] `g20` has an empty `.illustration` in `scenes.c`, although you listed it as illustrated. Set the filename or confirm it has no picture.
- [ ] Illustrate the remaining scenes (`g21` to `g81`, plus any alternative versions)
- [ ] Decide which scenes share an illustration (Save Points, endings, the Commons, Clinic rooms, ...)
- [ ] Set the filename in `.illustration` for each scene (max 10 characters, no extension; the file lives in `illustrations/<name>.png`)

### 1.4 Character sprites for Chris

Only the **back view** is done, in both variants: `n` (no shield) and `d` (default shield). In `scenes.c`, only `g03` uses a sprite (`"back"`).

- [ ] Export all remaining sprites from `alice_spritesheet.kra`
- [ ] Optimise them for the game (the originals are big; crop, resize, trim transparent areas, reduce colours if useful)
- [ ] Settle on a sprite naming convention (`character_create_new()` now uses `gfx/sprites` as the folder), e.g. `gfx/sprites/<sprite_type>_<variant>.png`
- [ ] Set `sprite_type` and the position/size fields in all scenes where Chris appears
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

Why a char with `'\0'` as "off": variants are already single characters in `struct player_character`, so any future variant works without code changes. Because designated initializers zero-fill omitted fields, **existing scenes need no edits**; only scenes that want to force something set `.force_variant = 'd'`. (`scene_scratch()` already zeroes the whole struct, so it is fine too.)

How it differs from `restore_variant`: `restore_variant` **changes the game state** (`protagonist.variant`) when entering the scene. `force_variant` should only change **what is drawn** and must not touch `protagonist.variant`.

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

### Gameplay systems

Done so far:

- [x] Ending scenes (no actions) are shown and end the game
- [x] Basic battle outcome logic with a shield: a lost battle with shield `d` shatters it (`d` to `n`) and returns to the previous scene
- [x] Save-point scenes restore health (temporary, name-based)

Still open:

- [ ] Real skill checks for most tests (see 1.2)
- [ ] Inventory and loot (`MAX_INVENTORY`, `found`, `altering_object_index`)
- [ ] Saving and loading the game (`character_save()` / `character_load()` exist but nothing calls them; the current scene and flags would need saving too)
- [ ] Actual save points: `g31` and `g45` only heal, they do not save
- [ ] Ways to get the shield back (`restore_variant` exists but no scene uses it)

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

## 4. Bugs and clean-up

Fixed since the first review:

- [x] `game_loop()` and `scene_needs_test()` disagreed on the "no test" value
- [x] `force_alt` leaking between scenes
- [x] `scene_needs_test()` / `scene_test_difficulty()` with an unknown scene id (now return `'n'` / 0)
- [x] Unknown scene id in `game_loop()` (now logged and the loop ends)
- [x] Ending scenes with zero actions

Still open (the UI items come from the older files I was given; verify they are still true):

- [ ] `ui_txt.c`: the selected scene id is always taken from `actions_target_ids`, even when the alt version is shown (`actions_target_ids_alt` should be used).
- [ ] `ui_txt.c`: `get_action_number(4)` accepts `0` to `4`, but action `0` leads to index `-1`. It should accept `1` to the number of visible actions.
- [ ] `ui_sdl.c`: the window title was "ASCII Fantasy Tactics"; it should be "Project Delta" (`GAME_TITLE` now exists, so it could use that).
- [ ] `game_loop()`: if the player loses a battle with the shield (`d`) in a scene entered directly from the start (no `previous_scene_id`), the shield is not used up and the game over scene is reached. Probably intended, but worth a note.
- [ ] `game_loop()`: if the previous scene was itself a fight or a skill-test scene, re-entering it re-runs its test with `skip_effects` set. Check this behaves as intended.
- [ ] `scenes_tmp.c` is an older copy of `scenes.c`. Remove it from the project when no longer needed.
- [ ] `AMOUNT_OF_SCENES` (now 81: 80 story scenes + 1 scratch scene) must be updated by hand whenever scenes are added or removed.
