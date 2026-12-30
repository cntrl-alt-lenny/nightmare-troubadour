#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int Ov020_ChooseMarkFittingSummonSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_EffectFitsSlot(effect, player, slot) != 0) {
                Ov020_QueueAddSlotEffect(player, slot, (u8)effect->player | ((u8)effect->slot << 8), 8, 0);
            }
        }
    }
    effect->targets[0] = 1;
    return 1;
}
