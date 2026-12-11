#include <stddef.h>
#include "npc.h"

/* name, line, sprite { file, x, y, w, h }.  Row position == enum value in npc.h. */
const struct npc npcs[NPC_COUNT] = {
    { "", "", { "", 0, 0, 0, 0 } },
    { "Getekkeper", "Hello, this is my line.", { "gatekeeper_sitting", 40, 30, 0, 0 } },
    { "Getekkeper", "Hello, this is my line.", { "gatekeeper_talking", 50, 30, 0, 0 } },
};

const struct npc *npc_get(int npc_index) {
    if (npc_index <= NPC_NONE || npc_index >= NPC_COUNT) { return NULL; }
    return &npcs[npc_index];
}
