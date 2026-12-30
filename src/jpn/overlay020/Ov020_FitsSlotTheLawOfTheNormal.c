#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bc718(int player, int slot);
extern int func_ov020_021c4a60(int a, int b);

int Ov020_FitsSlotTheLawOfTheNormal(Ov020Effect *unusedEffect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021bc718(player, slot) == 0) {
        return 0;
    }
    return func_ov020_021c4a60(player, slot) <= 2;
}
