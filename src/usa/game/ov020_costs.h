/* Check costs and apply changes to life points. */
#ifndef GAME_OV020_COSTS_H_
#define GAME_OV020_COSTS_H_

#include "ov020_effect.h"

void Ov020_ChangeLifePoints(int gain);
void Ov020_ComputeEffectLifePointChanges(Ov020Effect *self, int *out);
void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
void func_ov020_021d3150(int player, int handIndex);
int func_ov020_021eb6f8(Ov020Effect *effect);
int func_ov020_021eba78(Ov020Effect *effect);
int Ov020_GetSpellCounterCost(Ov020Effect *effect);
int Ov020_HasDiscardCostCards(
        int player, int count, int excludedCopy, int monstersOnly, int spellsOnly);
int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId);
void Ov020_PayChainEnergyCost(int player);

#endif /* GAME_OV020_COSTS_H_ */
