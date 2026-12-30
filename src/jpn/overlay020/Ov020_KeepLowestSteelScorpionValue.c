#include "game/card_ids.h"
#include "../game/ov020_effects.h"

/* Keep the minimum of the incoming value and all card 0x1130 node values.
 * Return 0 so Ov020_FindSlotNodeWhere visits every node. */
int Ov020_KeepLowestSteelScorpionValue(Ov020Node *node, void *context) {
    int *lowest = context;

    if (node->effectId == CARD_ID_1130) {
        u16 value = node->value;
        int v = *lowest;
        if (v >= value) {
            v = value;
        }
        *lowest = v;
    }
    return 0;
}
