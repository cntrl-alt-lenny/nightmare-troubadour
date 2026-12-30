/* Resolve effects that summon, revive or equip monsters. */
#ifndef GAME_OV020_RESOLVE_SUMMON_H_
#define GAME_OV020_RESOLVE_SUMMON_H_

#include "ov020_effect.h"

int Ov020_ResolveEquipTarget(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_ResolveFusionSummon(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveNegateAndDestroySummon(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReviveBothOnOffFieldTrigger(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveReviveCompleteMaterialGroup(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReviveForBothPlayers(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReviveGraveTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveReviveOrSendChosenDeckKind(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveReviveSelf(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSummonFilteredDeckChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSummonFusionChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSummonFusionWithEffectId(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSummonMultipleListChoices(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *context);
int Ov020_ResolveSummonRemovedTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSummonSingleToken(Ov020Effect *effect, Ov020Effect *unusedPrevious);

#endif /* GAME_OV020_RESOLVE_SUMMON_H_ */
