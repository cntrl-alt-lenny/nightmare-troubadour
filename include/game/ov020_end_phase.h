/* Run effects that expire or take effect in the End Phase. */
#ifndef GAME_OV020_END_PHASE_H_
#define GAME_OV020_END_PHASE_H_

int Ov020_EndPhaseCard5255(int turnPlayer);
int Ov020_EndPhaseCrushCardVirus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov020_EndPhaseDeckDevastationVirus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov020_EndPhaseDestinyBoard(int turnPlayer);
int Ov020_EndPhaseDestroyMatchingSlots(int turnPlayer);
int Ov020_EndPhaseFinalCountdown(int side);
int Ov020_EndPhasePikerusSecondSight(int turnPlayer, int unused1, int unused2, int unused3);
int Ov020_UpdateEndPhaseTurnCounter(int player, int effectId, int duration);

#endif /* GAME_OV020_END_PHASE_H_ */
