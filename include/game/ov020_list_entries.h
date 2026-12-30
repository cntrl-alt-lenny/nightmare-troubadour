/* Parallel labels inside the card list. */
#ifndef GAME_OV020_LIST_ENTRIES_H_
#define GAME_OV020_LIST_ENTRIES_H_

#include "game/types.h"
#include "ov020_card_word.h"

extern Ov020CardWord gOv020_CardListCards[];
extern u16 gOv020_CardListAreas[];
#define LIST_CARDS gOv020_CardListCards
#define LIST_AREAS gOv020_CardListAreas

#endif
