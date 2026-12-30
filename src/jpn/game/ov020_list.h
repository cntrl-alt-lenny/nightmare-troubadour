#ifndef GAME_OV020_LIST_H_
#define GAME_OV020_LIST_H_

#include "../game/ov020_card_word.h"
#include "game/types.h"
#include "game/ov020_choice_ids.h"

/* The list can hold 128 entries. AddToCardList stops advancing the count at 127.
 * Each parallel halfword holds the area below the one-based selection order. */
typedef struct {
    int player;
    int mode;
    int chosen;
    u32 count;
    Ov020CardWord cards[LIST_CAPACITY];
    u16 areaAndOrder[LIST_CAPACITY];
} Ov020CardList;

extern Ov020CardList gOv020_CardList;

#define CARD_LIST gOv020_CardList

void Ov020_ListCardsForExactIdInHandOrDeck(int player, int unused, int card);
void Ov020_ListCardsForNamedHandOrDeckSummon(int player, int effectId, int filter);

#endif /* GAME_OV020_LIST_H_ */
