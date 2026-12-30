#include "../game/ov020_battle.h"

extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int func_ov020_021be07c(int player, int slot);

int Ov020_CanActivateZeroAttackerOnce(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event != 0xd) {
        return 0;
    }
    if (Ov020_SlotHasEffectKind(effect->player, effect->slot, 0x1119, 3) != 0) {
        return 0;
    }
    if (gOv020_Battle.player == 1 - effect->player && gOv020_Battle.other == effect->player &&
            gOv020_Battle.otherSlot == effect->slot) {
        if (func_ov020_021be07c(gOv020_Battle.player, gOv020_Battle.slot) != 0) {
            return 1;
        }
    }
    return 0;
}
