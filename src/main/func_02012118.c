#include "game/deck_cards.h"
extern int func_020122c8(DeckCards *deck);

int func_02012118(const DeckCards *deck) {
    DeckCards copy = *deck;

    return func_020122c8(&copy);
}
