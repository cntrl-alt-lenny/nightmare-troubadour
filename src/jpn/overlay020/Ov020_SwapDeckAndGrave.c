#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_piles.h"

/* Exchanges the player's deck and grave, with their counts. */
void Ov020_SwapDeckAndGrave(int player) {
    int i;
    int offset = (player & 1) * (int)sizeof(Ov020Player);
    /* Separate bases for deckCount and graveCount preserve the original indexed loads. */
    int deckCount = *(int *)((char *)gOv020_Duel_DeckCount + offset);
    int graveCount = *(int *)((char *)gOv020_Duel_GraveCount + offset);

    i = (deckCount > graveCount ? deckCount : graveCount) - 1;
    if (i >= 0) {
        Ov020Player *record = (Ov020Player *)((char *)&gOv020_Duel + offset);
        Ov020CardWord *grave = record->grave + i;
        Ov020CardWord *deck = record->deck + i;
        do {
            Ov020_SwapCardWords(deck, grave);
            grave--;
            deck--;
        } while (--i >= 0);
    }
    *(int *)((char *)gOv020_Duel_DeckCount + offset) = graveCount;
    *(int *)((char *)gOv020_Duel_GraveCount + offset) = deckCount;
}
