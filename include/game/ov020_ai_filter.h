/* The test that says whether a card may be picked. Apart from the duel, so that
 * game/prototypes.h can name it as well. */
#ifndef GAME_OV020_AI_FILTER_H_
#define GAME_OV020_AI_FILTER_H_

typedef int (*Ov020AiFilter)(int player, int area, int index);

#endif /* GAME_OV020_AI_FILTER_H_ */
