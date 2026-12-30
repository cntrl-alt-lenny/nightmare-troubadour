#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_AiHasFlipTargetAfterPlacement(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int targets;

    if (Ov020_GetSlot(effect->player, effect->slot)->flags >> 20 & 1) {
        return 0;
    }
    effect->category = 1;
    targets = Ov020_CountFittingSlotsOf(effect, 1 - effect->player);
    effect->category = 3;
    return targets != 0;
}
