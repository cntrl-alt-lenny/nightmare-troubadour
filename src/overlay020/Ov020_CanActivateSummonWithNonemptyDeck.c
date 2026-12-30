#include "game/ov020_duel.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_activation_summon.h"

int Ov020_CanActivateSummonWithNonemptyDeck(Ov020Effect *effect, Ov020Effect *context) {
    unsigned int deckCount = gOv020_Duel.players[effect->player & 1].deckCount;

    if (deckCount == 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonWithFreeZone(effect, context);
}
