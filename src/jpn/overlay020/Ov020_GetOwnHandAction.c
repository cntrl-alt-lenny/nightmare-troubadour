#include "../game/ov020_chain.h"
#include "../game/ov020_selection.h"

/* A selection filter: any card in the hand of the current effect's player may be picked. */
int Ov020_GetOwnHandAction(int player, int area, int unusedIndex) {
    Ov020Effect *p = EFFECTS.effect;
    if (player == p->player && area == 11) return 2048;
    return 0;
}
