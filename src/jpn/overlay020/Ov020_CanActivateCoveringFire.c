#include "../game/ov020_battle.h"

int Ov020_CanActivateCoveringFire(Ov020Effect *effect, Ov020Effect *unusedContext) {
    switch (effect->event) {
    case 0xd:
    case 0x12:
    case 0x13:
    case 0x14:
        if (gOv020_Battle.direct == 0 && gOv020_Battle.player != effect->player &&
                gOv020_Battle.other == effect->player &&
                Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->card.id != 0) {
            if (Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->faceUp != 0) {
                return 1;
            }
        }
        break;
    }
    return 0;
}
