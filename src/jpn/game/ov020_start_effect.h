/* Start card effects by choosing costs, targets and options. */
#ifndef GAME_OV020_START_EFFECT_H_
#define GAME_OV020_START_EFFECT_H_

#include "ov020_effect.h"

int Ov020_StartCheckSourceAndQueueActivation(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartChooseAndDiscardHandCard(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartChooseEffectAndPayCost(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartChooseOneTribute(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartDiscardCost(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartOfferEffectAndApplyCost(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartOptionalActivation(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartOptionalExtraAttack(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartOptionalLifePointCost(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartOptionalSpecialSummon(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartOptionalSummonFromHand(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartPayLifePoints(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartPitchBlackPowerStone(Ov020Effect *self, Ov020Effect *previous);
int Ov020_StartSelectAndSendSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartSelectAndTributeMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartSendHandCost(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartSkullLair(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_StartTributeSelf(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartTributeSelfOrClearEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_StartTypeZeroMagicCrusher(Ov020Effect *self, Ov020Effect *arg);

#endif /* GAME_OV020_START_EFFECT_H_ */
