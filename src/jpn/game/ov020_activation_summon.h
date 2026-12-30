/* Check activation conditions for summons and Fusion material recovery. */
#ifndef GAME_OV020_ACTIVATION_SUMMON_H_
#define GAME_OV020_ACTIVATION_SUMMON_H_

#include "ov020_effect.h"

/* The previous link is ignored but is passed to preserve the call sequence. */
int Ov020_CanActivateFusionFromList(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateReviveUnmarkedSelf(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateSelfTributeOrMarkedRecovery(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateSummonFromBothGraves(Ov020Effect *self, Ov020Effect *unused1);
int Ov020_CanActivateSummonFromDeckOrList(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateSummonFromHandList(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateSummonOneWithTwoNonMonsters(Ov020Effect *effect, Ov020Effect *context);
int func_ov020_021f4188(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateSummonWithNonemptyDeck(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateTributeSelfToSpecialSummon(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateUnionEquipOrSummon(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateWithDeckOrListEntry(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithHandAndSummonPermission(Ov020Effect *effect, Ov020Effect *context);

#endif /* GAME_OV020_ACTIVATION_SUMMON_H_ */
