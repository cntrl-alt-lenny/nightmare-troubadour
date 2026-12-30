#include "../game/ov020_effect.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021be07c(int player, int slot);
extern int func_ov020_021ba370(int player, int slot, int targetPlayer, int targetSlot);

int func_ov020_02219dc0(Ov020Effect *effect, int player, int slot) {
    int equipPlayer, equipSlot;
    int equippedOn;
    int target;

    equipPlayer = Ov020_GetTargetSlot(effect, 0) & 0xff;
    target = Ov020_GetTargetSlot(effect, 0);
    equipSlot = ((u16)target >> 8) & 0xff;
    equippedOn = Ov020_GetEquippedSlot(equipPlayer, equipSlot);

    if (func_ov020_021be07c(player, slot) == 0) {
        return 0;
    }
    if (equippedOn != 0xffff && equippedOn != (u16)((u8)player | ((u8)slot << 8))) {
        if (func_ov020_021ba370(equipPlayer, equipSlot, player, slot) != 0) {
            return 1;
        }
    }
    return 0;
}
