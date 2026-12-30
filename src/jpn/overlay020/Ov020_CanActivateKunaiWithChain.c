#include "../game/ov020_battle.h"

extern int func_ov020_021be07c(int player, int slot);

int Ov020_CanActivateKunaiWithChain(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 0x12 || effect->event == 0x13) {
        int attacker = gOv020_Battle.player;
        int slot = gOv020_Battle.slot;

        if (Ov020_GetSlot(attacker, slot)->card.id != 0 && Ov020_GetSlot(attacker, slot)->battlePosition == 0 &&
                func_ov020_021be07c(attacker, slot) != 0) {
            if (effect->player != attacker) {
                return 2;
            }
        }
    }
    return 1;
}
