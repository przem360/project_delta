#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
#include "scenes.h"
#include "battle.h"
#include "npc.h"
#include "globals.h"
#include "ui_sdl.h"
#include "helpers.h"
#include "character.h"
#include "settings.h"
#include "log.h"

SDL_Surface *screen;

struct illustration_cache_entry {
    char filename[11];
    SDL_Surface *surface;
};

static struct illustration_cache_entry illustration_cache[UI_MAX_ILLUSTRATIONS];
static int illustration_cache_count;

SDL_Surface *ui_sdl_get_illustration(const char *filename);

/* ---------- Character sprites ---------- */

struct sprite_cache_entry {
    char path[256];
    SDL_Surface *surface;   /* NULL = file failed to load (remembered, so we don't retry every redraw) */
};

static struct sprite_cache_entry sprite_cache[UI_MAX_SPRITES];
static int sprite_cache_count = 0;

/* Builds "<folder>/<name>_<sprite_type>_<variant>.png". Returns 0 if scene has no sprite. */
static int ui_sdl_build_sprite_path(const struct scene *scene, char *out, size_t size) {
    char name[33];
    int i;

    if (scene == NULL || scene->sprite_type[0] == '\0') { return 0; }

    for (i = 0; i < (int)sizeof(name) - 1 && protagonist.name[i] != '\0'; i++) {
        name[i] = (char)tolower((unsigned char)protagonist.name[i]);
    }
    name[i] = '\0';

    if (force_shield_on == 1)  { protagonist.variant = 'd'; }
    if (force_shield_off == 1) { protagonist.variant = 'n'; }

    snprintf(out, size, "%s/%s_%s_%c.png", protagonist.folder, name, scene->sprite_type, protagonist.variant);
    return 1;
}

static SDL_Surface *ui_sdl_get_sprite(const char *path) {
    int i;
    SDL_Surface *loaded;
    SDL_Surface *converted;

    for (i = 0; i < sprite_cache_count; i++) {
        if (strcmp(sprite_cache[i].path, path) == 0) { return sprite_cache[i].surface; }
    }

    if (sprite_cache_count >= UI_MAX_SPRITES) { return NULL; }

    snprintf(sprite_cache[sprite_cache_count].path, sizeof(sprite_cache[0].path), "%s", path);
    sprite_cache[sprite_cache_count].surface = NULL;

    loaded = IMG_Load(path);
    if (loaded == NULL) {
        var_log("sss", "Unable to load sprite", path, IMG_GetError());
    } else {
        converted = SDL_DisplayFormatAlpha(loaded);   /* 32 bpp with per-pixel alpha */
        SDL_FreeSurface(loaded);
        sprite_cache[sprite_cache_count].surface = converted;
    }

    return sprite_cache[sprite_cache_count++].surface;
}

/* Nearest-neighbour scaling (SDL 1.2 has none built in). src must be 32 bpp. */
static SDL_Surface *ui_sdl_scale_surface(SDL_Surface *src, int w, int h) {
    SDL_Surface *dst;
    int x, y;

    dst = SDL_CreateRGBSurface(SDL_SWSURFACE, w, h, 32,
                               src->format->Rmask, src->format->Gmask,
                               src->format->Bmask, src->format->Amask);
    if (dst == NULL) { return NULL; }

    SDL_LockSurface(src);
    SDL_LockSurface(dst);
    for (y = 0; y < h; y++) {
        Uint32 *srow = (Uint32 *)((Uint8 *)src->pixels + (y * src->h / h) * src->pitch);
        Uint32 *drow = (Uint32 *)((Uint8 *)dst->pixels + y * dst->pitch);
        for (x = 0; x < w; x++) {
            drow[x] = srow[x * src->w / w];
        }
    }
    SDL_UnlockSurface(dst);
    SDL_UnlockSurface(src);

    SDL_SetAlpha(dst, SDL_SRCALPHA, 255);
    return dst;
}

/* Draws the PNG at `path` at (sx, sy) relative to the illustration, scaled to sw x sh (0 = native). */
static void ui_sdl_blit_sprite(const struct scene *scene, const char *path, int sx, int sy, int sw, int sh) {
    SDL_Surface *image;
    SDL_Surface *scaled;
    SDL_Surface *illustration;
    SDL_Rect dst;
    SDL_Rect clip;
    int w, h;

    image = ui_sdl_get_sprite(path);
    if (image == NULL) { return; }

    w = (sw > 0) ? sw : image->w;
    h = (sh > 0) ? sh : image->h;

    dst.x = UI_ILLUSTRATION_X + sx;
    dst.y = UI_ILLUSTRATION_Y + sy;

#if UI_SPRITE_CLIP_TO_ILLUSTRATION
    /* Frame = the real size of this scene's illustration; if it has none
     * (or it failed to load), fall back to the UI_ILLUSTRATION_W/H constants. */
    clip.x = UI_ILLUSTRATION_X;
    clip.y = UI_ILLUSTRATION_Y;
    clip.w = UI_ILLUSTRATION_W;
    clip.h = UI_ILLUSTRATION_H;

    illustration = ui_sdl_get_illustration(scene->illustration);
    if (illustration != NULL) {
        clip.w = (Uint16)illustration->w;
        clip.h = (Uint16)illustration->h;
    }
    SDL_SetClipRect(screen, &clip);
#else
    (void)clip;
    (void)illustration;
#endif

    if (w == image->w && h == image->h) {
        SDL_BlitSurface(image, NULL, screen, &dst);
    } else {
        scaled = ui_sdl_scale_surface(image, w, h);
        if (scaled != NULL) {
            SDL_BlitSurface(scaled, NULL, screen, &dst);
            SDL_FreeSurface(scaled);
        }
    }

#if UI_SPRITE_CLIP_TO_ILLUSTRATION
    SDL_SetClipRect(screen, NULL);   /* restore: text, stats and actions must draw everywhere */
#endif
}

/* Protagonist sprite */
void ui_sdl_draw_sprite(const struct scene *scene) {
    char path[256];
    if (!ui_sdl_build_sprite_path(scene, path, sizeof(path))) { return; }
    ui_sdl_blit_sprite(scene, path, scene->sprite_x, scene->sprite_y, scene->sprite_w, scene->sprite_h);
}

/* NPC (whenever the scene has one) and enemy (only while alive). Each uses its own default
 * sprite/position from npcs[] / enemies[], unless the scene overrides x/y. */
void ui_sdl_draw_actors(const struct scene *scene) {
    char path[256];
    const struct npc *np;
    if (scene == NULL) { return; }

    np = npc_get(scene->npc);
    if (np != NULL && np->sprite.file[0] != '\0') {
        snprintf(path, sizeof(path), "%s/%s.png", UI_NPC_SPRITE_DIR, np->sprite.file);
        ui_sdl_blit_sprite(scene, path, sprite_x(&np->sprite, &scene->npc_pos), sprite_y(&np->sprite, &scene->npc_pos),
                           np->sprite.w, np->sprite.h);
    }
    if (enemy_alive(scene->is_enemy) && enemies[scene->is_enemy].sprite.file[0] != '\0') {
        const struct sprite_overlay *sp = &enemies[scene->is_enemy].sprite;
        snprintf(path, sizeof(path), "%s/%s.png", UI_ENEMY_SPRITE_DIR, sp->file);
        ui_sdl_blit_sprite(scene, path, sprite_x(sp, &scene->enemy_pos), sprite_y(sp, &scene->enemy_pos), sp->w, sp->h);
    }
}

static void ui_sdl_free_sprites(void) {
    int i;
    for (i = 0; i < sprite_cache_count; i++) {
        if (sprite_cache[i].surface != NULL) { SDL_FreeSurface(sprite_cache[i].surface); }
    }
    sprite_cache_count = 0;
}

/* ---------- end: Character sprites ---------- */

static TTF_Font *ui_font = NULL;

static TTF_Font *ui_sdl_get_font(void) {
    if (ui_font != NULL) { return ui_font; }
    ui_font = TTF_OpenFont("fonts/cc.yal.6w4.ttf", UI_FONT_SIZE);
    if (ui_font == NULL) {
        fprintf(stderr, "Unable to load font: %s\n", TTF_GetError());
    }

    return ui_font;
}

static void ui_sdl_draw_text(int x, int y, const char *text, SDL_Color color) {
    SDL_Surface *text_surface;
    SDL_Rect dst;
    TTF_Font *font;
    font = ui_sdl_get_font();
    if (font == NULL) { return; }

    text_surface = TTF_RenderUTF8_Blended(font, text, color);
    if (text_surface == NULL){ return; }

    dst.x = x;
    dst.y = y;

    SDL_BlitSurface(text_surface, NULL, screen, &dst);
    SDL_FreeSurface(text_surface);
}

void ui_sdl_draw_character_stats(void) {
    SDL_Color color = {255,255,255,0};
    char buffer[64];
    ui_sdl_draw_text(UI_STATS_X, UI_STATS_Y, protagonist.name, color);
    snprintf(buffer, sizeof(buffer), "HP: %d/%d", protagonist.health, protagonist.max_health);
    ui_sdl_draw_text(UI_STATS_X, UI_STATS_Y + 24, buffer, color);
}

SDL_Surface *ui_sdl_get_illustration(const char *filename) {
    int i;
    char path[256];
    SDL_Surface *surface;

    if (filename == NULL || filename[0] == '\0') { return NULL; }

    /* Already loaded? */
    for (i = 0; i < illustration_cache_count; i++)
    {
        if (strcmp(illustration_cache[i].filename, filename) == 0)
            return illustration_cache[i].surface;
    }

    if (illustration_cache_count >= UI_MAX_ILLUSTRATIONS) { return NULL; }
    snprintf(path, sizeof(path), "gfx/bcks/%s.png", filename);
    surface = IMG_Load(path);

    if (surface == NULL) {
        fprintf(stderr,  "Unable to load illustration '%s': %s\n", path, IMG_GetError());
        return NULL;
    }

    strcpy(illustration_cache[illustration_cache_count].filename, filename);
    illustration_cache[illustration_cache_count].surface = surface;
    illustration_cache_count++;

    return surface;
}

void ui_sdl_free_illustrations(void) {
    int i;
    for (i = 0; i < illustration_cache_count; i++) {
        if (illustration_cache[i].surface != NULL) {
            SDL_FreeSurface( illustration_cache[i].surface);
            illustration_cache[i].surface = NULL;
        }
    }
    illustration_cache_count = 0;
}



int ui_sdl_init(void) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) < 0) {
        fprintf(stderr, "SDL Error: %s\n", SDL_GetError());
        return -1;
    }

    if (TTF_Init() < 0) {
        fprintf(stderr, "SDL_ttf Error: %s\n", TTF_GetError());
        SDL_Quit();
        return -1;
    }

    if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
        fprintf(stderr, "SDL_image Error: %s\n", IMG_GetError());
        TTF_Quit();
        SDL_Quit();
        return -1;
    }

    screen = SDL_SetVideoMode(SDL_W, SDL_H, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);

    if (screen == NULL) {
        fprintf(stderr, "SDL_SetVideoMode Error: %s\n", SDL_GetError());
        IMG_Quit();
        TTF_Quit();
        SDL_Quit();
        return -1;
    }

    SDL_WM_SetCaption(GAME_TITLE, NULL);

    illustration_cache_count = 0;

    return 0;
}

void ui_sdl_draw_background(void) {
    Uint32 color;
    color = SDL_MapRGB(screen->format, 0, 0, 0);
    SDL_FillRect(screen, NULL, color);
}

void ui_sdl_draw_illustration(const struct scene *scene) {
    SDL_Surface *image;
    SDL_Rect dst;
    if (scene == NULL) { return; }
    if (scene->illustration[0] == '\0') { return; }

    image = ui_sdl_get_illustration(scene->illustration);

    if (image == NULL) { return; }

    dst.x = 10;
    dst.y = 10;

    SDL_BlitSurface(image,NULL,screen,&dst);
}

int ui_sdl_draw_scene_text(const char *text, int y) {
    int i;
    int line_count;
    char lines[UI_MAX_WRAP_LINES][UI_MAX_WRAP_LINE_LEN];
    SDL_Color color = {255, 255, 255, 0};

    if (text == NULL) { return y; }

    line_count = ui_wrap_text(text, UI_TEXT_WIDTH_CHARS, lines, UI_MAX_WRAP_LINES);

    for (i = 0; i < line_count; i++) {
        ui_sdl_draw_text(UI_SCENE_TEXT_X, y, lines[i], color);
        y += UI_LINE_HEIGHT;
    }

    return y;
}

void ui_sdl_draw_text_highlighted(int x, int y, const char *text, int highlighted) {
    SDL_Color color = highlighted ? (SDL_Color)UI_COLOR_SELECTED : (SDL_Color)UI_COLOR_TEXT;
    if (text == NULL) { return; }
    ui_sdl_draw_text(x, y, text, color);
}

void ui_sdl_draw_actions(const struct scene *scene, int first_row, int selected, int force_alt){
    int action_count;
    int i;
    int line;
    int line_count;
    int left_y;
    int right_y;
    int x;
    int y;
    char lines[UI_MAX_WRAP_LINES][UI_MAX_WRAP_LINE_LEN];

    if (scene == NULL){ return; }

    action_count = count_actions(scene, force_alt);
    left_y = first_row;
    right_y = first_row;

    for (i = 0; i < action_count; i++) {
        if ((i % 2) == 0) {
            /* Left column */
            x = UI_ACTIONS_X;
            y = left_y;
        } else {
            /* Right column */
            x = UI_ACTIONS_X + UI_ACTION_COLUMN_WIDTH_PIXELS;
            y = right_y;
        }

        if (force_alt<=0) { line_count = ui_wrap_text(scene->actions[i], UI_ACTION_COLUMN_WIDTH_CHARS, lines, UI_MAX_WRAP_LINES); }
        else { line_count = ui_wrap_text(scene->actions_alt[i], UI_ACTION_COLUMN_WIDTH_CHARS, lines, UI_MAX_WRAP_LINES); }

        for (line = 0; line < line_count; line++) {
            ui_sdl_draw_text_highlighted(x, y, lines[line], i == selected);
            y += UI_LINE_HEIGHT;
        }

        if ((i % 2) == 0) {
            left_y = y + UI_ACTION_SPACING;
        } else {
            right_y = y + UI_ACTION_SPACING;
        }
    }
}

static SDLKey ui_sdl_string_to_key(const char *name) {
    if (name == NULL || name[0] == '\0') { return SDLK_UNKNOWN; }

    /* Single printable character */
    if (name[1] == '\0') { return (SDLKey)tolower((unsigned char)name[0]); }
    if (strcasecmp(name, "UP") == 0) { return SDLK_UP; }
    if (strcasecmp(name, "DOWN") == 0) { return SDLK_DOWN; }
    if (strcasecmp(name, "LEFT") == 0) { return SDLK_LEFT; }
    if (strcasecmp(name, "RIGHT") == 0) { return SDLK_RIGHT; }
    if (strcasecmp(name, "RETURN") == 0) { return SDLK_RETURN; }
    if (strcasecmp(name, "ENTER") == 0) { return SDLK_RETURN; }
    if (strcasecmp(name, "SPACE") == 0) { return SDLK_SPACE; }
    if (strcasecmp(name, "ESC") == 0) { return SDLK_ESCAPE; }
    if (strcasecmp(name, "ESCAPE") == 0) { return SDLK_ESCAPE; }
    if (strcasecmp(name, "TAB") == 0) { return SDLK_TAB; }
    if (strcasecmp(name, "BACKSPACE") == 0) { return SDLK_BACKSPACE; }
    return SDLK_UNKNOWN;
}

enum ui_action ui_sdl_wait_for_action(void) {
    SDL_Event event;
    SDLKey key_up;
    SDLKey key_down;
    SDLKey key_left;
    SDLKey key_right;
    SDLKey key_ok;
    SDLKey key_cancel;
    SDLKey key_quit;
    key_up     = ui_sdl_string_to_key(settings.key_up);
    key_down   = ui_sdl_string_to_key(settings.key_down);
    key_left   = ui_sdl_string_to_key(settings.key_left);
    key_right  = ui_sdl_string_to_key(settings.key_right);
    key_ok     = ui_sdl_string_to_key(settings.key_ok);
    key_cancel = ui_sdl_string_to_key(settings.key_cancel);
    key_quit   = ui_sdl_string_to_key(settings.key_quit);

    while (1) {
        if (SDL_WaitEvent(&event) == 0) { continue; }

        switch (event.type) {
            case SDL_QUIT:
                return UI_ACTION_QUIT;
            case SDL_KEYDOWN:
            {
                SDLKey key = event.key.keysym.sym;

                if (settings.use_arrows)
                {
                    switch (key) {
                        case SDLK_UP:
                            return UI_ACTION_UP;
                        case SDLK_DOWN:
                            return UI_ACTION_DOWN;
                        case SDLK_LEFT:
                            return UI_ACTION_LEFT;
                        case SDLK_RIGHT:
                            return UI_ACTION_RIGHT;
                        default:
                            break;
                    }
                }

                if (key == key_up) { return UI_ACTION_UP; }
                if (key == key_down) { return UI_ACTION_DOWN; }
                if (key == key_left) { return UI_ACTION_LEFT; }
                if (key == key_right) { return UI_ACTION_RIGHT; }
                if (key == key_ok) { return UI_ACTION_OK; }
                if (key == key_cancel) { return UI_ACTION_CANCEL; }
                if (key == key_quit) { return UI_ACTION_QUIT; }

                break;
            }

            case SDL_JOYHATMOTION:

                if (!settings.joypad_enabled)
                    break;

                switch (event.jhat.value) {
                    case SDL_HAT_UP:
                        return UI_ACTION_UP;
                    case SDL_HAT_DOWN:
                        return UI_ACTION_DOWN;
                    case SDL_HAT_LEFT:
                        return UI_ACTION_LEFT;
                    case SDL_HAT_RIGHT:
                        return UI_ACTION_RIGHT;
                    default:
                        break;
                }
                break;

            case SDL_JOYBUTTONDOWN:
                if (!settings.joypad_enabled) { break; }

                switch (event.jbutton.button) {
                    case 0:
                        return UI_ACTION_OK;
                    case 1:
                        return UI_ACTION_CANCEL;
                    default:
                        break;
                }

                break;
            default:
                break;
        }
    }
}

int ui_sdl_show_scene(const char *sid, int force_alt) {
    int current_scene_index;
    int action_count;
    int selected;
    int row;
    char full_text[SCENE_FULL_TEXT_LEN];

    current_scene_index = get_scene_index_by_id(sid);

    if (current_scene_index < 0) { return -1; }

    action_count = count_actions(&scenes[current_scene_index], force_alt);

    if (action_count == 0) { return -1; }

    selected = 0;

    while (1) {
        /* Draw whole screen */

        ui_sdl_draw_background();
        ui_sdl_draw_illustration(&scenes[current_scene_index]);
        ui_sdl_draw_actors(&scenes[current_scene_index]);   /* behind the protagonist */
        ui_sdl_draw_sprite(&scenes[current_scene_index]);
        ui_sdl_draw_character_stats();

        row = UI_SCENE_TEXT_Y;

        scene_full_text(&scenes[current_scene_index], force_alt, full_text, sizeof(full_text));
        row = ui_sdl_draw_scene_text(full_text, row);

        row += UI_ACTIONS_GAP;

        ui_sdl_draw_actions(&scenes[current_scene_index], row, selected, force_alt);

        SDL_Flip(screen);

        /* Wait for user input */

        switch (ui_sdl_wait_for_action()) {
            case UI_ACTION_UP:
                if (selected >= 2) { selected -= 2; }
                break;
            case UI_ACTION_DOWN:
                if (selected + 2 < action_count) { selected += 2; }
                break;
            case UI_ACTION_LEFT:
                if ((selected % 2) == 1) { selected--; }
                break;
            case UI_ACTION_RIGHT:
                if ((selected % 2) == 0 && selected + 1 < action_count) { selected++; }
                break;
            case UI_ACTION_OK:
                if (force_alt<=0) { snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", scenes[current_scene_index].actions_target_ids[selected]); }
                else { snprintf(selected_scene_id, sizeof(selected_scene_id), "%s", scenes[current_scene_index].actions_target_ids_alt[selected]); }
                return selected + 1;
            case UI_ACTION_CANCEL:
                /* Reserved for future use */
                break;
            case UI_ACTION_QUIT:
                return -1;
            default:
                break;
        }
    }
}

void ui_sdl_close(void) {
    ui_sdl_free_illustrations();
    ui_sdl_free_sprites();
    if (ui_font != NULL) { TTF_CloseFont(ui_font); ui_font = NULL; }
    SDL_Quit();
}
