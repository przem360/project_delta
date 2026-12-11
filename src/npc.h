#ifndef NPC_H
#define NPC_H

#include "sprite.h"

/* One constant per NPC. NPC_NONE (0) = "no NPC in this scene", which is also what a scene
 * gets when it doesn't set `.npc`. Add new NPCs before NPC_COUNT and add a row to npcs[]
 * in npc.c at the same position. */
enum {
    NPC_NONE = 0,
    NPC_GATE_1,
    NPC_GATE_2,

    NPC_COUNT
};

struct npc {
    char name[33];                 /* shown in front of the line: "Mike: ..." */
    char line[61];                 /* what the NPC says; empty = says nothing */
    struct sprite_overlay sprite;  /* default sprite and position */
};

extern const struct npc npcs[NPC_COUNT];

/* Returns the NPC for an index from scene.npc, or NULL for NPC_NONE / out of range. */
const struct npc *npc_get(int npc_index);

#endif
