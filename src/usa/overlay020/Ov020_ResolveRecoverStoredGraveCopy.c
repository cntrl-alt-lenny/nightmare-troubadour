#include "../game/ov020_field.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveRecoverStoredGraveCopy(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int idx = Ov020_FindInGrave(effect->player, effect->copy);

    if (idx >= 0) {
        Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player, &DUEL.players[effect->player & 1].grave[idx]);
    }
    return 0;
}
