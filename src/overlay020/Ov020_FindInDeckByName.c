#include "game/ov020_field.h"
#include "game/ov020_duel.h"
#include "game/ov020_battle.h"
#include "game/ov020_card_search.h"

extern int Card_HasSameName(int first, int second);

/* Returns the Deck index of the first card with the same name as `id`, or -1. */
int Ov020_FindInDeckByName(int player, int id) {
    int offset = PLAYER_OFFSET(player);
    unsigned int count = gOv020_Duel.players[player & 1].deckCount;
    unsigned int i;
    for (i = 0; i < count; i++) {
        Ov020CardWord *deck = (Ov020CardWord *)((char *)&DUEL + offset + 0x298);
        Ov020Player *row = (Ov020Player *)((char *)&DUEL + offset);
        if (Card_HasSameName(deck[i].id, id) != 0)
            return i;
        count = row->deckCount;
    }
    return -1;
}
