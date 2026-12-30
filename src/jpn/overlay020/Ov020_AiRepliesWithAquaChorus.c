#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

/* A face-up own monster shares its name with another face-up monster, on either side. */
int Ov020_AiRepliesWithAquaChorus(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (Ov020_GetSlot(effect->player, slot)->card.id != 0 && Ov020_GetSlot(effect->player, slot)->faceUp != 0) {
            if (func_ov020_021c0bfc(effect->player, slot) > 0) {
                return 1;
            }
        }
    }
    return 0;
}
