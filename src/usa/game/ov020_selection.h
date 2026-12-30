/* game/ov020_selection.h: the state of the duel's current selection or prompt. */
#ifndef GAME_OV020_SELECTION_H_
#define GAME_OV020_SELECTION_H_

#include "game/types.h"
#include "ov020_effect.h"

int Ov020_CanPlayHandCardById(int side, int handIndex, int id);
int Ov020_CanPlayHandOrSetCard(Ov020Effect *self, Ov020Effect *other);
int Ov020_CanPlaySetSlotById(int side, int slot, int id);
int Ov020_CanUseFaceUpEffect(Ov020Effect *effect, Ov020Effect *previous);
int func_ov020_021ed100(int player, int slot, int id);
void Ov020_ChangeSelectedBattlePosition(int action);
void Ov020_DispatchSelectedAction(void);
int Ov020_FilterControlExchangeMonster(int player, int area, int index);
int Ov020_FilterFengshengMirrorSpirit(int player, int area, int index);
int Ov020_FilterOtherHandCard(int player, int area, int unusedIndex);
int Ov020_FilterOtherHandMonster(int player, int area, int index);
int Ov020_FilterRequestPlayerMonster(int player, int area, int index);
int Ov020_GetOpponentHandAction(int player, int area, int unusedIndex);
int Ov020_GetOpponentHandOrSlotAction(int player, int area, int index);
int Ov020_GetOwnHandAction(int player, int area, int unusedIndex);
int Ov020_GetUnusedDarkScorpionAction(int player, int area, int index);

#endif /* GAME_OV020_SELECTION_H_ */
