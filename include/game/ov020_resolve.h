/* Resolve card effects that change the duel or its active effects. */
#ifndef GAME_OV020_RESOLVE_H_
#define GAME_OV020_RESOLVE_H_

#include "ov020_effect.h"

int Ov020_ResolveAddOneSelfCounter(Ov020Effect *effect);
int Ov020_ResolveApplyEffectToOpponent(Ov020Effect *effect);
int Ov020_ResolveApplyKindThreeToTarget(Ov020Effect *effect);
int Ov020_ResolveApplyKindTwoToFittingSlots(Ov020Effect *effect);
int Ov020_ResolveApplyKindTwoToTarget(Ov020Effect *effect);
int Ov020_ResolveApplyOpponentEffectWithValue(Ov020Effect *effect);
int Ov020_ResolveApplyOpposingPlayerEffectByTurn(Ov020Effect *effect);
int Ov020_ResolveApplyPlayerEffect(Ov020Effect *effect);
int Ov020_ResolveApplyPlayerZeroEffect(Ov020Effect *effect);
int Ov020_ResolveChangeFittingTargetPosition(Ov020Effect *effect);
int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveLinkSelfToBattleSlot(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveMarkFittingMonsterSlots(Ov020Effect *effect);
int Ov020_ResolveRedirectAttackToStoredTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRedirectEffectTarget(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveSwitchFittingPositions(Ov020Effect *effect);
int Ov020_ResolveTheDragonsBead(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveTheUnhappyMaiden(Ov020Effect *self);
int Ov020_ResolveTypeZeroMagicCrusher(Ov020Effect *effect);

#endif /* GAME_OV020_RESOLVE_H_ */
