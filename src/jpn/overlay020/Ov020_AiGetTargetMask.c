#include "game/ov020_areas.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiGetTargetMask(Ov020AiFilter filter) {
    int bitmask = 0;
    int player, slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (filter(player, slot, 0) != 0) {
                bitmask |= 1 << (slot + player * AI_MASK_SHIFT);
            }
        }
    }
    return bitmask;
}
