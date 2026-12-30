#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

int Ov020_ResolveMucusYolk(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0) {
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id,
                (u16)(((u8)((data_ov020_0227f9cc.turnPlayer == effect->player) + 1) << 4) | 2), 0);
    }
    return 0;
}
