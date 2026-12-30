#include "game/ov020_areas.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"

extern int Card_HasSameName(int first, int second);

/* Moves the first card of that name from the deck to the slot, face up. Returns 0 if none is
 * there. */
int Ov020_PlaceDeckCardByName(int player, int cardId, int slot) {
    int i;
    Ov020CardWord *card;
    Ov020Player *state;
    int side = player & 1;

    i = 0;
    /* Keep the byte offsets for deckCount to match the indexed loads. */
    if (i < *(u32 *)((char *)gOv020_Duel_DeckCount + side * (int)sizeof(Ov020Player))) {
        state = &DUEL.players[side];
        card = state->deck;
        do {
            if (Card_HasSameName(card->id, cardId)) {
                Ov020_QueueMoveCopyToSlot(player, DECK,
                        state->deck[i].player + (state->deck[i].index << 1), player, slot, 1, 0);
                return 1;
            }
            i++;
            card++;
        } while (i < state->deckCount);
    }
    return 0;
}
