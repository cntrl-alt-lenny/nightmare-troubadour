#include "../game/ov020_battle.h"

int func_ov020_021f3b14(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->copy == Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        if (Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0
                && Ov020_GetSlot(effect->player, effect->slot)->battlePosition != 0) {
            return 1;
        }
        return 0;
    }
    if (effect->player == gOv020_Battle.other && effect->slot == gOv020_Battle.otherSlot
            && gOv020_Battle.savedSlots[1].battlePosition != 0
            && effect->copy == gOv020_Battle.savedSlots[1].card.player + gOv020_Battle.savedSlots[1].card.index * 2) {
        return 1;
    }
    return 0;
}
