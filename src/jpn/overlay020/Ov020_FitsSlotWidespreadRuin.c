#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_FitsSlotWidespreadRuin(Ov020Effect *effect, int player, int slot) {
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
    if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
        return 0;
    }
    if (effect->choiceCount != 0) {
        return effect->targets[0] == Ov020_GetSlotAttack(player, slot);
    }
    return 1;
}
