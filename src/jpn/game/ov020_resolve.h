/* Resolve card effects that change the duel or its active effects. */
#ifndef GAME_OV020_RESOLVE_H_
#define GAME_OV020_RESOLVE_H_

#include "ov020_effect.h"

int Ov020_ResolveAddOneSelfCounter(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyEffectToOpponent(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyEffectToSelf(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyKindThreeToTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyKindTwoToFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyKindTwoToTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyOpponentEffectWithValue(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyOpposingPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyOwnPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unused1);
int Ov020_ResolveApplyPlayerEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplyPlayerZeroEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveApplySelfSlotEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveBlockSelectedZones(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveChangeFittingTargetPosition(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDestinyBoard(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveDimensionhole(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveFairyBox(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveGain3000OrLose5000OrBoth(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveLastWill(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveLinkSelfToBattleSlot(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveLinkTargetToActiveMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveMarkFittingMonsterSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveOrdealOfATraveler(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveParasiteParacide(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolvePitchBlackPowerStone(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRedirectAttackToFittingTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRedirectAttackToStoredTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveRedirectEffectTarget(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveReplaceFieldSpell(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSetTargetFaceDownDefence(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSkullLair(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSwitchFittingPositions(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveTheDragonsBead(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveTheUnhappyMaiden(Ov020Effect *self, Ov020Effect *unusedPrevious);
int Ov020_ResolveTypeZeroMagicCrusher(Ov020Effect *effect, Ov020Effect *unusedPrevious);

#endif /* GAME_OV020_RESOLVE_H_ */
