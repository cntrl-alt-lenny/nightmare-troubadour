#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c4a60(int player, int slot);

int Ov020_FitsSlotOpposingFaceUpLevelFour(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (player != 1 - effect->player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return func_ov020_021c4a60(player, slot) == 4;
}
