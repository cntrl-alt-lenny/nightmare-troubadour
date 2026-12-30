/* Build, open and select cards from a duel card list. */
#ifndef GAME_OV020_LIST_ACTIONS_H_
#define GAME_OV020_LIST_ACTIONS_H_

#include "ov020_card_word.h"
#include "ov020_effect.h"

void Ov020_AddToCardList(int player, int area, int sourceIndex);
int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);
int Ov020_CountListableCards(int player, int card, int filter);
Ov020CardWord *Ov020_GetChosenListCard(void);
Ov020CardWord *Ov020_GetListCard(int index);
Ov020CardWord *Ov020_GetListCardByOrder(int order);
int Ov020_GetListSelectionOrder(int index);
void Ov020_OpenCardList(int player, int mode, int card, int filter);
void Ov020_RemoveListSelection(int removedOrder);
void Ov020_SelectListCardByOrder(int order);
void Ov020_SetChosenListIndex(int index);
void Ov020_SetListSelectionOrder(int index, int order);

#endif /* GAME_OV020_LIST_ACTIONS_H_ */
