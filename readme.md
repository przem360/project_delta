# Project Delta

**Project Delta** is an illustrated text adventure in the spirit of the classic *choose your own adventure* books. You read a scene, look at the picture, pick one of up to four actions, and the story branches from there. Some choices lead to dead ends, some to danger, and a few to very different endings.

## The story

You are a freelance retriever. A wealthy father has hired you to find his missing daughter and bring her home. The trail leads you to a ruined metro entrance on the edge of the Sprawl, and from there down, deeper and deeper underground.

The descent is split into three zones:

1. **The Station**: an abandoned platform, a gatekeeper who sells information, the Track Rats' hideout and the crowded Turnstile Market.
2. **The Flooded Depths**: a flood-control chamber, the lantern-lit Cistern Commons, a makeshift Clinic and a shrine of forgotten names.
3. **The Technical Tunnels**: a patrolled substation, a dusty server room, the Engineer's den and, at the very bottom, a train that officially does not exist.

You will meet people who are hiding from their pasts, and you may find that the woman you were sent to retrieve does not want to be found. In the end the choice is yours: bring her back, walk away alone, or board the train with her.

Your decisions along the way (how you talk to people, whether you fight or sneak, who you trust) change which paths are open to you. There are multiple endings.

## Features

- 80+ hand-illustrated scenes with character sprites and NPCs (work in progress)
- Branching story with several endings
- Three interchangeable front-ends sharing the same game logic:
  - **SDL**: the full graphical version with illustrations
  - **ncurses**: a text-mode interface for the terminal
  - **plain text**: a simple fallback that works anywhere
- Configurable controls (keyboard or joypad in the SDL version)

## Building

Project Delta is written in C (C99) and built with the provided `Makefile`. The graphical version uses **SDL 1.2**.

On Debian/Ubuntu, install the dependencies with:

```
sudo apt install libsdl1.2-dev libsdl-image1.2-dev libsdl-ttf2.0-dev libncurses-dev
```

Then build:

```
make
```

This produces two executables:

| Executable | Interface |
|------------|-----------|
| `game_sdl` | Graphical (SDL 1.2) with illustrations |
| `game_nc`  | Terminal (ncurses) |

To remove the build products and logs:

```
make clean
```

## Running

```
./game_sdl
```

or

```
./game_nc
```

Run the game from its own folder, so it can find `settings.cfg`, the `fonts/` folder and the `gfx/` folder (PNG files, one per scene).

If the chosen interface cannot start, the game automatically falls back to the plain text mode. You can also force text mode yourself:

```
./game_sdl --force-txt
```

(short form: `-t`)

## Controls

| Action | Default keys |
|--------|--------------|
| Move selection | Arrow keys or `W` `A` `S` `D` |
| Confirm | `Enter` |
| Cancel | `Esc` |
| Quit | `Q` |

In the SDL version a joypad works too (D-pad to move, first button to confirm, second to cancel). In plain text mode you simply type the number of the action you want.

All of this can be changed in `settings.cfg`, which also holds options such as the ncurses text width and logging.

## Project layout

| File | Purpose |
|------|---------|
| `main.c` | Entry point and main game loop |
| `scenes.c` / `scenes.h` | All story scenes and their connections |
| `character.c` / `character.h` | The player character and its stats |
| `ui.c` | Chooses which interface to use |
| `ui_sdl.c`, `ui_nc.c`, `ui_txt.c` | The three interfaces |
| `settings.c` | Reads and writes `settings.cfg` |
| `log.c` | Debug log, written to `delta.log` |

## Status

The game is fully playable from start to finish, but it is still under active development. Combat and skill tests are currently placeholders (you choose whether to win or lose a fight, and skill checks always pass), a couple of conversation scenes are still marked `PLACEHOLDER`, and illustrations are being added scene by scene.
