#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotOpposingSetDefenceMonster(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (player != 1 - effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->battlePosition != 0;
}
