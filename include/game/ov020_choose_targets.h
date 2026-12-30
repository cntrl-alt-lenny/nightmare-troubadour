/* Choose and record the targets of a card effect. */
#ifndef GAME_OV020_CHOOSE_TARGETS_H_
#define GAME_OV020_CHOOSE_TARGETS_H_

#include "ov020_effect.h"

int Ov020_ChooseAttackingSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChooseAttribute(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChooseDeclaredCardName(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChooseEquipTarget(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ChooseFieldTargetForOptionTwo(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ChooseGraveRemovalTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChooseGraveTargetsForBothPlayers(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChooseListTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChooseMultipleListTargets(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_ChooseOpponent(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_ChoosePitchBlackPowerStone(Ov020Effect *p, Ov020Effect *x);
int Ov020_ChoosePlayerFieldTarget(Ov020Effect *self, Ov020Effect *context);
int Ov020_ChooseReplacementEffectTarget(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_FitsAlternateMonsterTarget(Ov020Effect *effect, int b, int c);
int Ov020_FitsAlternateSpellOrTrap(Ov020Effect *effect, int player, int slot);
int Ov020_FitsDarkMagicianTribute(Ov020Effect *effect, int player, int slot);
int Ov020_FitsFreeZoneExceptLast(Ov020Effect *effect, int player, int slot);
int Ov020_FitsOpponentThenOwnSlot(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSameSideAlternateMonster(Ov020Effect *effect, int b, int c);
int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);
int Ov020_FitsUnusedOpponentMonsterZone(Ov020Effect *effect, int player, int slot);
int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);
int Ov020_TargetsOneMonsterSlot(Ov020Effect *effect);
/* A lone Trap Monster in a monster slot also qualifies. */
int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);

#endif /* GAME_OV020_CHOOSE_TARGETS_H_ */
