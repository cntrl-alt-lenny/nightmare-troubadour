/* Start field selections, test available actions and record the choice. */
#ifndef GAME_OV020_FIELD_SELECTION_H_
#define GAME_OV020_FIELD_SELECTION_H_

#include "ov020_ai_filter.h"

void Ov020_CancelAttackSelection(int player, int slot);
void Ov020_ClearSelectionAction(void);
int Ov020_RunFieldSelectionScreen(void);
void func_ov020_0222c5a4(Ov020AiFilter filter);

void func_ov020_0224dcf4(int player, int cardId, Ov020AiFilter filter);

#endif /* GAME_OV020_FIELD_SELECTION_H_ */
