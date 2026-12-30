#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

/* An own face-down Defense Position monster that the effect reaches. */
int Ov020_FitsSlotShiftingShadows(Ov020Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
