#include "../game/ov020_field.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanSummonFromDeckById(int player, int cardId) {
    int deckIndex;
    Ov020CardWord *card;

    deckIndex = Ov020_FindInDeckByName(player, cardId);
    if (deckIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].deck[deckIndex];
    return Ov020_GetSpecialSummonMask(player, COPY_AT(card));
}
