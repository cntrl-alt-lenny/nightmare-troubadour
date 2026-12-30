#ifndef GAME_DECK_CARDS_H_
#define GAME_DECK_CARDS_H_

#include "types.h"

typedef struct DeckCards {
    u32 count, sideCount, fusionCount;
    u16 cards[80], side[15], fusion[15];
} DeckCards;                        /* 0xe8 bytes */

#endif /* GAME_DECK_CARDS_H_ */
