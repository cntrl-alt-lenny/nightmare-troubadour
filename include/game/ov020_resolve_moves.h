/* Resolve card effects that move, reveal or destroy cards. */
#ifndef GAME_OV020_RESOLVE_MOVES_H_
#define GAME_OV020_RESOLVE_MOVES_H_

#include "ov020_effect.h"

int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveRandomOpponentDiscard(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRecoverSelfFromGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRemoveTargetFromPlay(Ov020Effect *effect);
int Ov020_ResolveReorderDeckTop(Ov020Effect *effect);
int Ov020_ResolveReturnFittingSlotsToHand(Ov020Effect *effect);
int Ov020_ResolveReturnTargetToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReturnTargetToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSkipOpponentDraw(Ov020Effect *effect);

#endif /* GAME_OV020_RESOLVE_MOVES_H_ */
