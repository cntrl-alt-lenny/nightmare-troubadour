/* Recheck lasting card effects as the field changes. */
#ifndef GAME_OV020_RECHECK_H_
#define GAME_OV020_RECHECK_H_

#include "game/types.h"

int Ov020_IsCardNegatedByField(int player, int id);
int Ov020_RecheckConvulsionOfNature(void);
s32 Ov020_RecheckExodiaNecross(void);
s32 Ov020_RecheckMysticalBeastSerket(void);
int Ov020_RecheckThunderNyanNyan(void);
void Ov020_RefreshProhibitionExceptions(int player, int slot);

#endif /* GAME_OV020_RECHECK_H_ */
