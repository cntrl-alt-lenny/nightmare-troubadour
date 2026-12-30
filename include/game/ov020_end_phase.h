/* Run effects that expire or take effect in the End Phase. */
#ifndef GAME_OV020_END_PHASE_H_
#define GAME_OV020_END_PHASE_H_

#include "types.h"

int Ov020_EndPhaseCrushCardVirus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov020_EndPhaseDeckDevastationVirus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov020_EndPhasePikerusSecondSight(int turnPlayer, int unused1, int unused2, int unused3);
int Ov020_UpdateEndPhaseTurnCounter(int player, int effectId, int duration);

#endif /* GAME_OV020_END_PHASE_H_ */
