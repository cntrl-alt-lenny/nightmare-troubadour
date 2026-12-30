#ifndef GAME_DECK_CARDS_H_
#define GAME_DECK_CARDS_H_

#include "types.h"

typedef struct DeckCards {
    u32 count, unk04, unk08;
    u16 unk0c[80], unkac[15], unkca[15];
} DeckCards;                        /* 0xe8 bytes */

#endif /* GAME_DECK_CARDS_H_ */
