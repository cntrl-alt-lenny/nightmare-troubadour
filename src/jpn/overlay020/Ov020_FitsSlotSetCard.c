#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotSetCard(Ov020Effect *unusedEffect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->faceUp == 0;
}
