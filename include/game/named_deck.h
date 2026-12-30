#ifndef GAME_NAMED_DECK_H_
#define GAME_NAMED_DECK_H_

#include "game/deck_cards.h"

typedef struct NamedDeck {
    u8 language;
    char name[23];
    DeckCards deck;                 /* 0x18 */
} NamedDeck;                        /* 0x100 bytes, also used for recipes */

#endif
