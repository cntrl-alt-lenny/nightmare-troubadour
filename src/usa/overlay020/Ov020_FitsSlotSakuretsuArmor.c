#include "../game/ov020_battle.h"

extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotSakuretsuArmor(Ov020Effect *effect, int player, int slot) {
    if (effect->player == player) {
        return 0;
    }
    if (slot >= 5) {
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
    if (gOv020_Battle.player != player || gOv020_Battle.slot != slot) {
        return 0;
    }
    return func_ov020_021be1c0(player, slot) != 0;
}
