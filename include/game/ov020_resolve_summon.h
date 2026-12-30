/* Resolve effects that summon, revive or equip monsters. */
#ifndef GAME_OV020_RESOLVE_SUMMON_H_
#define GAME_OV020_RESOLVE_SUMMON_H_

#include "ov020_effect.h"

int Ov020_ResolveReviveBothOnOffFieldTrigger(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ResolveReviveForBothPlayers(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *previous);

#endif /* GAME_OV020_RESOLVE_SUMMON_H_ */
