/* Resolve card effects that move, reveal or destroy cards. */
#ifndef GAME_OV020_RESOLVE_MOVES_H_
#define GAME_OV020_RESOLVE_MOVES_H_

#include "ov020_effect.h"

int Ov020_ResolveChooseGraveRecoveryOrReturn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDestroyAndCountForLifeChange(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDestroyByExtremeStat(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDiscardFromChosenHand(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDiscardDeclaredNameOrRandom(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveDrawCards(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDrawThenDiscard(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveNegateAndDestroyAcrossAreas(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveRandomOpponentDiscard(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRecoverRemovedTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRecoverSelfFromGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRemoveGraveTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRemoveTargetFromPlay(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReorderDeckTop(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReturnFittingSlotsToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReturnGraveChoiceToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReturnOfTheDoomed(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReturnTargetToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReturnTargetToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRevealAndTestForDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRevealHiddenCards(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSearchDeckWithAutoSelection(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSearchPolymerization(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSendDeckChoiceToGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSkipOpponentDraw(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveTemporarilyRemoveMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious);

#endif /* GAME_OV020_RESOLVE_MOVES_H_ */
