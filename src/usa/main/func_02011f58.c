#include "game/deck_cards.h"
extern int func_02012108(DeckCards *deck);

int func_02011f58(const DeckCards *deck) {
    DeckCards copy = *deck;

    return func_02012108(&copy);
}
