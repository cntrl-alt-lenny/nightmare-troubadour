#ifndef GAME_OV020_CARD_WORD_H_
#define GAME_OV020_CARD_WORD_H_

#include "types.h"

/* A card and the copy of it that is in play: `index * 2 + player` numbers the copy. */
typedef struct Ov020CardWord {
    union {
        struct {
            u32 id : 13;
            u32 player : 1;
            u32 marked : 1;
            u32 moveMarks : 2;
            u32 battleDestructionMark : 1;
            u32 opposingEffect : 1;
            u32 destroyed : 1;
            u32 fromEarlierTurn : 1;
            u32 used : 1;
            u32 index : 8;
            u32 unk30 : 2;
        };
        u32 raw;
    };
} Ov020CardWord;

void Ov020_DestroyHandCard(int player, int index, const Ov020CardWord *card, int opposing);
void *Ov020_GetCardWord(int player, int area, int index);
void *Ov020_GetCardWordByCopy(int copy);

#endif /* GAME_OV020_CARD_WORD_H_ */
