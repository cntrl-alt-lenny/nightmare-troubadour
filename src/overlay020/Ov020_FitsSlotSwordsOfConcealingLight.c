#include "game/ov020_areas.h"
#include "game/ov020_effect.h"
#include "game/ov020_player.h"
#include "game/ov020_effect_steps.h"

/* An opposing monster that is not already face down in defence position. */
int Ov020_FitsSlotSwordsOfConcealingLight(Ov020Effect *effect, int player, int slot) {
    u32 id = Ov020_GetSlot(player, slot)->card.id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player != 1 - effect->player) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            return 0;
        }
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return 1;
}
