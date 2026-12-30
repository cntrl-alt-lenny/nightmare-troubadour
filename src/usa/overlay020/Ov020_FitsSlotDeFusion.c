#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);
extern int Card_IsFusion(int id);

int Ov020_FitsSlotDeFusion(Ov020Effect *unusedEffect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (slot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    return Card_IsFusion(id) != 0;
}
