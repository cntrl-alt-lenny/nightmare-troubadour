#include "game/ov020_player.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_summon.h"

/* Turns the face-down target face up. */
int Ov020_ResolveBookOfTaiyou(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        u16 location = target;
        u8 slot = (int)location >> 8;

        if (Ov020_GetSlot(player, (short)slot)->faceUp == 0) {
            if (Ov020_GetSlot(player, (short)slot)->battlePosition != 0) {
                Ov020_TryChangePosition(effect, player, slot, 1, 1);
            } else {
                Ov020_FlipCardByEffect(effect, player, slot, 1);
            }
        }
    }
    return 0;
}
