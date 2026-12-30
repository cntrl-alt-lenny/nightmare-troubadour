#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotOpposingFaceUpGroupEffect(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player == player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
