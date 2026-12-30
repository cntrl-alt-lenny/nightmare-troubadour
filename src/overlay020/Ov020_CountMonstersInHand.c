#include "game/ov020_field.h"
#include "game/card_text.h"
#include "game/ov020_card_search.h"

int Ov020_CountMonstersInHand(int player) {
    u32 i = 0;
    int count = 0;
    Ov020CardWord *card;
    Ov020Player *state;

    if (i < DUEL.players[player & 1].handCount) {
        state = &DUEL.players[player & 1];
        card = state->hand;
        do {
            if (Card_IsMonster(card->id) != 0) {
                count++;
            }
            i++;
            card++;
        } while (i < state->handCount);
    }
    return count;
}
