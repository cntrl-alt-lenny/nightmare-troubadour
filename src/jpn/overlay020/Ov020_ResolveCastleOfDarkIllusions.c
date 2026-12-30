#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c4a50(int player, int slot);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov020_ResolveCastleOfDarkIllusions(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player, slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
        return 0;
    }
    Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 1);
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                    Ov020_GetSlot(player, slot)->faceUp != 0 &&
                    func_ov020_021c4a50(player, slot) == 2) {
                Ov020_QueueAddSlotEffect(player, slot,
                        (u8)effect->player | ((u8)effect->slot << 8), 7, 0);
            }
        }
    }
    return 0;
}
