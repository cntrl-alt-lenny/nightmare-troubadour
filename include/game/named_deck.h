#ifndef GAME_NAMED_DECK_H_
#define GAME_NAMED_DECK_H_

#include "game/deck_cards.h"

typedef struct NamedDeck {
    u8 language;
    char name[23];
    DeckCards deck;                 /* 0x18 */
} NamedDeck;                        /* 0x100 bytes, also used for recipes */

/* These transfers also handle wireless packets. A deck can start on a
 * halfword boundary, so only access the header as bytes in the packet. */
#define NAMED_DECK_HEADER_SIZE (sizeof(NamedDeck) - sizeof(DeckCards))
extern void func_02012060(int player, void *destination);
extern void func_020120bc(int player, const void *source);

#endif
