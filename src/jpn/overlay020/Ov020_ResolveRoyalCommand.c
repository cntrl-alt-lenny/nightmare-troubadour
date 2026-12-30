#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_GetFlipKind(int id);

int Ov020_ResolveRoyalCommand(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (previous != 0 && Card_GetFlipKind(previous->id) == 1) {
        previous->activationNegated = 1;
        previous->effectNegated = previous->activationNegated;
        previous->sendToGrave = previous->effectNegated;
    }
    return 0;
}
