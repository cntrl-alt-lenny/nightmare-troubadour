#include "../game/ov020_field.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_resolve_moves.h"

int Ov020_ResolveRecoverSelfFromGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int index = Ov020_FindInGrave(effect->player, effect->copy);

    if (index >= 0) {
        Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
    }
    return 0;
}
