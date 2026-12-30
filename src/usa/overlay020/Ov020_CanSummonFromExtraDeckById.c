#include "../game/ov020_field.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_summon_rules.h"

int Ov020_CanSummonFromExtraDeckById(int player, int cardId) {
    int extraIndex;
    Ov020CardWord *card;

    extraIndex = Ov020_FindInExtraDeckByName(player, cardId);
    if (extraIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].extra[extraIndex];
    return Ov020_GetSpecialSummonMask(player, COPY_AT(card));
}
