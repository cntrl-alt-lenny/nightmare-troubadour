#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSendMarkedMonstersToGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int side;
    int slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2
            + Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        side = data_ov020_0227f9cc.turnPlayer ^ i;
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_SlotHasEffect(side, slot, 0x12ea) != 0) {
                Ov020_SendSlotToGrave(effect, side, slot);
            }
        }
    }
    return 0;
}
