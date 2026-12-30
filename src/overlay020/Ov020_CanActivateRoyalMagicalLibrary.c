#include "game/ov020_field.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateRoyalMagicalLibrary(Ov020Effect *effect, Ov020Effect *previous) {
    u32 deckCount = DUEL.players[effect->player & 1].deckCount;

    if (deckCount < 1) {
        return 0;
    }
    return Ov020_CanActivateSpendOwnSpellCounters(effect, previous);
}
