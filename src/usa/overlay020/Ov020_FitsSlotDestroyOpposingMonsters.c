#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_target_monster.h"

int Ov020_FitsSlotDestroyOpposingMonsters(Ov020Effect *effect, int player, int slot) {
    if (player == effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov020_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
