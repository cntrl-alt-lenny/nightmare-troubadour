#ifndef GAME_NAMED_DECK_H_
#define GAME_NAMED_DECK_H_

#include "game/types.h"
#include "deck_cards.h"

typedef struct NamedDeck {
    char unk00[0x104];
} NamedDeck;                        /* 0x104 bytes, also used for recipes */

#endif
