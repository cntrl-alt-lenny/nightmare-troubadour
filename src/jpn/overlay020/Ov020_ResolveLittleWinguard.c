#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
                                   int minFlipKind);

int Ov020_ResolveLittleWinguard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2
            + Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    Ov020_TryChangePosition(effect, effect->player, effect->slot, 0, 1);
    return 0;
}
