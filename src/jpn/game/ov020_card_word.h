#ifndef GAME_OV020_CARD_WORD_H_
#define GAME_OV020_CARD_WORD_H_

#include "game/types.h"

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
            u32 index : 7;
            u32 : 3;
        };
        u32 raw;
    };
} Ov020CardWord;

void Ov020_AddToExtraDeck(int player, const Ov020CardWord *card);
void Ov020_AddToHand(int player, const Ov020CardWord *card);
void Ov020_AddToRemoved(const Ov020CardWord *card, int value);
int Ov020_CardWordsEqual(Ov020CardWord *a, Ov020CardWord *b);
void Ov020_CopyCardWord(Ov020CardWord *dst, const Ov020CardWord *src);
void Ov020_DestroyHandCard(int player, int index, const Ov020CardWord *card, int opposing);
Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
void *Ov020_GetCardWordByCopy(int copy);
void Ov020_PutOnBottomOfDeck(int player, const Ov020CardWord *card);
void Ov020_PutOnTopOfDeck(int player, const Ov020CardWord *card);
int Ov020_RemoveDeckCardByWord(int player, Ov020CardWord *value);
int Ov020_RemoveExtraDeckCardByWord(int player, Ov020CardWord *value);
int Ov020_RemoveFromHand(int player, Ov020CardWord *value);
int Ov020_RemoveLastGraveCardByWord(int player, Ov020CardWord *word);
int Ov020_RemoveRemovedCardByWord(int player, Ov020CardWord *card);
void Ov020_SwapCardWords(Ov020CardWord *a, Ov020CardWord *b);

extern Ov020CardWord gOv020_MovingCard;

#endif /* GAME_OV020_CARD_WORD_H_ */
