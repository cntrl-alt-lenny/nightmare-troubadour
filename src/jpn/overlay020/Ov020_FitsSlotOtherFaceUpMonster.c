#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotOtherFaceUpMonster(Ov020Effect *effect, int player, int slot) {
    if (slot > 4) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return effect->copy != Ov020_GetSlot(player, slot)->card.index * 2 + Ov020_GetSlot(player, slot)->card.player;
}
