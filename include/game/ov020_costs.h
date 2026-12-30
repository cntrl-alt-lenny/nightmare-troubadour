/* Check costs and apply changes to life points. */
#ifndef GAME_OV020_COSTS_H_
#define GAME_OV020_COSTS_H_

#include "ov020_effect.h"

void Ov020_ComputeEffectLifePointChanges(Ov020Effect *self, int *out);
int Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
int func_ov020_021ed7c4(Ov020Effect *effect);
int func_ov020_021edb44(Ov020Effect *effect);
int Ov020_GetSpellCounterCost(Ov020Effect *effect);
void Ov020_PayChainEnergyCost(int player);

#endif /* GAME_OV020_COSTS_H_ */
