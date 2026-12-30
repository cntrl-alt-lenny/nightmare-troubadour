#include "../game/ov020_field.h"
#include "game/card_ids.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveRecoverPolymerization(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int index = Ov020_FindLastInGraveByName(effect->player, POLYMERIZATION);

    if (index >= 0) {
        Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
    }
    return 0;
}
