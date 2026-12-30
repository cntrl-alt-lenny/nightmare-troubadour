#include "../game/ov020_effect.h"
#include "../game/ov020_battle.h"

int Ov020_AiRepliesWithInjectionFairyLily(Ov020Effect *unusedEffect, Ov020Effect *unusedPrevious) {
    if (gOv020_Battle.player == gOv020_Battle.other) {
        return 0;
    }
    if (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->battlePosition != 0) {
        return 0;
    }
    return Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->battlePosition == 0;
}
