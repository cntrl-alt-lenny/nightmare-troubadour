#include "game/deck_cards.h"
extern int func_020120c0(DeckCards *deck);

int func_02011f10(const DeckCards *deck) {
    DeckCards copy = *deck;

    return func_020120c0(&copy);
}
