/* Start field selections, test available actions and record the choice. */
#ifndef GAME_OV020_FIELD_SELECTION_H_
#define GAME_OV020_FIELD_SELECTION_H_

#include "ov020_ai_filter.h"

void Ov020_CancelAttackSelection(int player, int slot);
void Ov020_StartKind7LocalSelection(Ov020AiFilter filter);

#endif /* GAME_OV020_FIELD_SELECTION_H_ */
