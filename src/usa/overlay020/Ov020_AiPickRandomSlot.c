#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiPickRandomSlot(int player, unsigned int mask) {
    int candidates[FIELD_SLOT + 1];
    int slot;
    int count;
    int shift;

    count = 0;
    shift = player * AI_MASK_SHIFT;
    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (mask & (1u << shift)) {
            candidates[count] = slot;
            count++;
        }
        shift++;
    }
    if (count <= 0) {
        return -1;
    }
    return candidates[Ov020_Random(count)];
}
