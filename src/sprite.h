#ifndef SPRITE_H
#define SPRITE_H

/* A PNG drawn on top of the illustration (SDL only; ignored by ncurses/stdio).
 * x/y are measured from the top-left corner of the illustration area.
 * file[0] == '\0' = nothing to draw. w/h 0 = PNG's native size. */
struct sprite_overlay {
    char file[21];             /* filename w/o extension, always .png */
    int  x;
    int  y;
    int  w;
    int  h;
};

/* Optional per-scene override of a sprite's default x and/or y.
 * Zero-initialised = no override, so scenes that don't mention it keep the defaults.
 * Use the macros:  .enemy_pos = POS_XY(200, 40)   .npc_pos = POS_X(30)   .npc_pos = POS_Y(90) */
struct sprite_pos {
    int use_x;
    int x;
    int use_y;
    int y;
};

#define POS_XY(px, py)  { 1, (px), 1, (py) }
#define POS_X(px)       { 1, (px), 0, 0 }
#define POS_Y(py)       { 0, 0, 1, (py) }

/* Final position of a sprite: the scene's override where set, else the sprite's own default. */
static inline int sprite_x(const struct sprite_overlay *s, const struct sprite_pos *p) {
    return p->use_x ? p->x : s->x;
}
static inline int sprite_y(const struct sprite_overlay *s, const struct sprite_pos *p) {
    return p->use_y ? p->y : s->y;
}

#endif
