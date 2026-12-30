#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_target_monster.h"

int Ov020_FitsSlotRevealOpposingMonster(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
