#include "../game/ov020_effects.h"

extern int Ov020_KeepLowestSteelScorpionValue(Ov020Node *node, void *context);

/* The start value 0x10000 is cut to 0 if no node lowers it. */
int func_ov020_021bb984(int player, int slot) {
    int lowest = 0x10000;

    Ov020_FindSlotNodeWhere(player, slot, Ov020_KeepLowestSteelScorpionValue, &lowest);
    return lowest & 0xffff;
}
