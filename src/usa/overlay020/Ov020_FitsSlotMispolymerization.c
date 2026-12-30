#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsFusion(int id);

int Ov020_FitsSlotMispolymerization(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Card_IsFusion(Ov020_GetSlot(player, slot)->card.id) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
