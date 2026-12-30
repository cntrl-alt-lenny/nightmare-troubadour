#include "../game/ov020_battle.h"

extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021d4fc8(Ov020Effect *effect, int a);

int func_ov020_0220f4b0(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int copy = effect->copy;

    if (copy == Ov020_GetSlot(effect->player, effect->slot)->card.player
                    + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        Ov020_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
    } else if (effect->player == gOv020_Battle.other && effect->slot == gOv020_Battle.otherSlot &&
            copy == gOv020_Battle.savedSlots[1].card.player + gOv020_Battle.savedSlots[1].card.index * 2) {
        func_ov020_021d4fc8(effect, 1);
    }
    return 0;
}
