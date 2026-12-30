#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_piles.h"

#define DECK_ROW(offset) ((Ov020Player *)((char *)&gOv020_Duel + (offset)))
/* Using the deck row for deckCount folds two address calculations together. */
#define DECK_COUNT(offset) (*(u32 *)((char *)gOv020_Duel_DeckCount + (offset)))

/* Takes one card out of the deck and closes the gap. Returns 0 if there is no such card. */
int Ov020_TakeDeckCardAt(int player, unsigned int index, int *out) {
    int offset = (player & 1) * (int)sizeof(Ov020Player);

    if (index < DECK_COUNT(offset)) {
        Ov020CardWord *card = DECK_ROW(offset)->deck + index;

        Ov020_CopyCardWord((Ov020CardWord *)out, card);
        --DECK_COUNT(offset);
        if (index < DECK_COUNT(offset)) {
            do {
                Ov020_CopyCardWord(DECK_ROW(offset)->deck + index,
                        DECK_ROW(offset)->deck + (index + 1));
                ++index;
            } while (index < DECK_ROW(offset)->deckCount);
        }
        return 1;
    }
    return 0;
}
