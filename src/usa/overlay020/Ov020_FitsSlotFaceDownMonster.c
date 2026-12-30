#include "game/ov020_areas.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotFaceDownMonster(Ov020Effect *unusedEffect, int player, int targetSlot) {
    if (targetSlot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov020_GetSlot(player, targetSlot)->card.id == 0) {
        return 0;
    }
    return Ov020_GetSlot(player, targetSlot)->faceUp == 0;
}
