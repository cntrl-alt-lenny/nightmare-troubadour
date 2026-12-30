#include "game/ov020_areas.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"

unsigned int Ov020_AiGetTributeMask(int player, int forSummon) {
    unsigned int mask = 0;
    int owner = 0;
    int slot = 0;

    for (; owner < 2; owner++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov020_AiCanTributeSlot(player, owner, slot, forSummon) != 0) {
                mask |= 1u << (slot + owner * AI_MASK_SHIFT);
            }
        }
    }
    return mask;
}
