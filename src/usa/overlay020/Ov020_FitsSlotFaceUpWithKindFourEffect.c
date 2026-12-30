#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_slot_effects.h"

int Ov020_FitsSlotFaceUpWithKindFourEffect(Ov020Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_SlotHasEffectKind(player, slot, effect->id, 4) != 0;
}
