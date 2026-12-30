#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"

/* Using the deck row for deckCount folds two address calculations together. */
#define DECK_COUNT(offset) (*(u32 *)((char *)gOv020_Duel_DeckCount + (offset)))
#define DECK_CARDS(offset) (((Ov020Player *)((char *)&gOv020_Duel + (offset)))->deck)

/* The count is read again after the call: that is needed to match. */
void Ov020_PutOnBottomOfDeck(int player, const Ov020CardWord *card) {
    int offset = (player & 1) * sizeof(Ov020Player);
    u32 count = DECK_COUNT(offset);

    Ov020_CopyCardWord(DECK_CARDS(offset) + count, card);
    DECK_COUNT(offset) = DECK_COUNT(offset) + 1;
}
