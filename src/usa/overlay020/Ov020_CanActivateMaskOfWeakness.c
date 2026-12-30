#include "../game/ov020_battle.h"

extern int func_ov020_021be1c0(int player, int slot);

int Ov020_CanActivateMaskOfWeakness(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int event = effect->event;
    int player = gOv020_Battle.player;
    int slot = gOv020_Battle.slot;

    if (!(event != 0x12 && event != 0x13 && event != 0x14)) {
        if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0 &&
                func_ov020_021be1c0(player, slot) != 0) {
            return 1;
        }
    }
    return 0;
}
