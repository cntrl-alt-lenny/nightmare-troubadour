/* Test whether a card can be activated in the current duel. */
#ifndef GAME_OV020_ACTIVATION_H_
#define GAME_OV020_ACTIVATION_H_

#include "ov020_effect.h"

int Ov020_CanActivateAgainstFaceDownDefender(Ov020Effect *unusedEffect, Ov020Effect *unusedContext);
int Ov020_CanActivateAppropriate(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateAstralBarrier(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateCaptureMonster(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateDefenceBattleEvent(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateDiscardSpellOnce(Ov020Effect *self, Ov020Effect *arg);
int Ov020_CanActivateDiscardSpellOrPlay(Ov020Effect *self, Ov020Effect *unused1);
int Ov020_CanActivateEnemyOwnedMonsterToGrave(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateExtraAttack(Ov020Effect *effect, Ov020Effect *context);
int func_ov020_021ee00c(int player, int index, Ov020Effect *other);
int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateOrdealOfATraveler(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivatePitchBlackPowerStone(Ov020Effect *effect, Ov020Effect *context);
int Ov020_CanActivateRedirectAttackOnOwnMonster(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateRedirectAttackOrEffect(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateRemoveFromOpposingGrave(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateRemoveFromOwnGrave(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateRemoveMonstersByLevel(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateSetTwoCardsDuringEnemyBattle(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov020Effect *other);
int Ov020_CanActivateSpellTrapResponse(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateSpendOwnSpellCounters(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateTheDragonsBead(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateToonDefense(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_CanActivateTurnMonsterFaceDown(Ov020Effect *unusedEffect, Ov020Effect *unusedContext);
int Ov020_CanActivateUltimateOffering(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithAnyMonsterInHand(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithCardsInOpposingDeck(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithCardsInOpposingHand(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithCardsInOwnDeck(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithDiscardCost(Ov020Effect *record, Ov020Effect *unusedContext);
int Ov020_CanActivateWithFaceUpDragon(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithFiveListableCards(Ov020Effect *self, Ov020Effect *unused1);
int Ov020_CanActivateWithHandSendCost(Ov020Effect *record, Ov020Effect *unusedContext);
int Ov020_CanActivateWithOtherHandCard(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithSourceSlotEffect(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithTargetsOnBothSides(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithTributableMonster(Ov020Effect *effect, Ov020Effect *unusedContext);
int Ov020_CanActivateWithTwoListableCards(Ov020Effect *effect, Ov020Effect *unusedContext);

#endif /* GAME_OV020_ACTIVATION_H_ */
