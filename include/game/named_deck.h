#ifndef GAME_NAMED_DECK_H_
#define GAME_NAMED_DECK_H_

#include "game/types.h"

typedef struct NamedDeck {
    u8 language;
    char name[25];
    char unk1a[0xea];
} NamedDeck;                        /* 0x104 bytes, also used for recipes */

#endif
