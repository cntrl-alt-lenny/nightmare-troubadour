#include "game/ov020_list_actions.h"
#include "game/ov020_areas.h"
#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"

extern int func_0202c064(int id);

/* The Dark Scorpion cards in the Deck when filter is 1, otherwise those in the Grave. */
void Ov020_ListCardsForDarkScorpionMeanaeTheThorn(int player, int unusedCard, int filter) {
    if (filter == 1) {
        unsigned int index = 0;
        if (DUEL.players[player & 1].deckCount > index) {
            Ov020CardWord *card = DUEL.players[player & 1].deck;
            Ov020Player *state = &DUEL.players[player & 1];
            do {
                if (func_0202c064(card->id)) {
                    Ov020_AddToCardList(player, DECK, index);
                }
                index++;
                card++;
            } while (index < state->deckCount);
        }
    } else {
        Ov020CardWord *card;
        char *state;
        unsigned int index = 0;
        if (DUEL.players[player & 1].graveCount > index) {
            card = DUEL.players[player & 1].grave;
            state = (char *)&DUEL.players[player & 1];
            do {
                if (func_0202c064(card->id)) {
                    Ov020_AddToCardList(player, GRAVE, index);
                }
                index++;
                card++;
            } while (index < ((Ov020Player *)state)->graveCount);
        }
    }
}
