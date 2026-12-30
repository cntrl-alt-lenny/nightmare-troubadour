#include "../game/ov020_battle.h"

extern int func_ov020_021be07c(int player, int slot);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

int Ov020_FitsSlotShift(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.other == player && gOv020_Battle.otherSlot == slot) {
        return 0;
    }
    return Ov020_CanAttackMonster(gOv020_Battle.player, gOv020_Battle.slot, player, slot, 0);
}
