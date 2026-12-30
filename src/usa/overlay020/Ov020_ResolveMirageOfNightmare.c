#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_QueueEffectDraw(int player, int count);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov020_ResolveMirageOfNightmare(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2 +
            Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    if (data_ov020_0227fc6c.turnPlayer != effect->player) {
        int count = 4 - gOv020_HandCounts[effect->player & 1].value;

        if (count != 0 && Ov020_QueueEffectDraw(effect->player, count) != 0) {
            Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 0x11, count);
        }
    } else {
        int count = Ov020_GetSlotEffectValue(effect->player, effect->slot, effect->id);

        if (count > 0) {
            Ov020_RequestRandomDiscard(effect->player, 0, count);
        }
    }
    return 0;
}
