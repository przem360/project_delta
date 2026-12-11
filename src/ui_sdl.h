#ifndef UI_SDL_H
#define UI_SDL_H

#define SDL_W                  800
#define SDL_H                  600

#define UI_MAX_ILLUSTRATIONS   32
#define UI_MAX_SPRITES         32
#define UI_ENEMY_SPRITE_DIR    "gfx/enemies"   /* <dir>/<enemies[].sprite.file>.png */
#define UI_NPC_SPRITE_DIR      "gfx/npcs"      /* <dir>/<npcs[].sprite.file>.png */
#define UI_SPRITE_CLIP_TO_ILLUSTRATION  1


#define UI_FONT_SIZE           16
#define UI_MARGIN              10

#define UI_ILLUSTRATION_X      UI_MARGIN
#define UI_ILLUSTRATION_Y      UI_MARGIN

#define UI_ILLUSTRATION_W      320
#define UI_ILLUSTRATION_H      180 // 240

#define UI_STATS_X             (UI_ILLUSTRATION_X + UI_ILLUSTRATION_W + 10)
#define UI_STATS_Y             UI_MARGIN

#define UI_TEXT_WIDTH_CHARS    60
#define UI_LINE_HEIGHT         20

#define UI_SCENE_TEXT_X        UI_MARGIN
#define UI_SCENE_TEXT_Y        240 // 180

#define UI_ACTIONS_X           UI_MARGIN
#define UI_ACTIONS_GAP         20

#define UI_COLOR_TEXT          {255, 255, 255, 0}
#define UI_COLOR_SELECTED      {255, 255,   0, 0}

#define UI_ACTION_COLUMN_WIDTH_CHARS 28
#define UI_ACTION_COLUMN_WIDTH_PIXELS 300

#define UI_ACTION_SPACING 10


enum ui_action {
    UI_ACTION_NONE = 0,
    UI_ACTION_UP,
    UI_ACTION_DOWN,
    UI_ACTION_LEFT,
    UI_ACTION_RIGHT,
    UI_ACTION_OK,
    UI_ACTION_CANCEL,
    UI_ACTION_QUIT
};


void ui_sdl_free_illustrations(void);

int ui_sdl_init(void);
int ui_sdl_show_scene(const char *sid, int force_alt);
void ui_sdl_close(void);

#endif
