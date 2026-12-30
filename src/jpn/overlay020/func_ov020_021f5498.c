#include "../game/ov020_battle.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int func_ov020_021f5498(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_SlotHasEffect(effect->player, effect->slot, effect->id) != 0) {
        return 0;
    }
    if (gOv020_Battle.direct != 0) {
        return 0;
    }
    return Ov020_GetSlot(gOv020_Battle.other, gOv020_Battle.otherSlot)->battlePosition != 0;
}
