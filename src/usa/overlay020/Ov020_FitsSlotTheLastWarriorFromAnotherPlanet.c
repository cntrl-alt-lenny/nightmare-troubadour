#include "../game/ov020_field.h"
#include "game/ov020_areas.h"

/* Another monster of the player that can be destroyed. */
int Ov020_FitsSlotTheLastWarriorFromAnotherPlanet(Ov020Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (COPY(Ov020_GetSlot(player, slot)->card) == effect->copy) {
        return 0;
    }
    return Ov020_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
