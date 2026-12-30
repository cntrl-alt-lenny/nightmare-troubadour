#include "../game/ov020_battle.h"

extern int func_ov020_021c4b94(int player, int slot);

int Ov020_CanActivateBarkOfDarkRuler(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (!(effect->event != 0x12 && effect->event != 0x13 && effect->event != 0x14)) {
        if (gOv020_Battle.player == effect->player &&
                Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->faceUp != 0 &&
                func_ov020_021c4b94(gOv020_Battle.player, gOv020_Battle.slot) == 3) {
            return 1;
        }
        if (gOv020_Battle.other == effect->player &&
                Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->faceUp != 0 &&
                func_ov020_021c4b94(gOv020_Battle.other, gOv020_Battle.otherSlot) == 3) {
            return 1;
        }
    }
    return 0;
}
