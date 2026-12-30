/* Queue and handle commands that move, create, reorder or display cards. */
#ifndef GAME_OV020_QUEUE_MOVES_H_
#define GAME_OV020_QUEUE_MOVES_H_

#include "ov020_card_word.h"
#include "ov020_effect.h"

void Ov020_CommandReverseDecks(void);
void Ov020_CommandSwapDecksAndGraves(void);
/* Send both halves of the random seed with the shuffle command. */
void Ov020_QueueDeckShuffle(int player);
void Ov020_QueueDestroyCardOutsideField(
        int player, int area, int unused, const Ov020CardWord *card, int opposing);
int func_ov020_021dc4f0(int player, int count, int reason);
void func_ov020_021d4470(unsigned int player, unsigned int mask);
void Ov020_QueueSwapDecksAndGraves(void);

#endif /* GAME_OV020_QUEUE_MOVES_H_ */
