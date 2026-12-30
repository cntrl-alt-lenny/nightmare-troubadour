/* Ask a player for a choice and read the reply. */
#ifndef GAME_OV020_REQUEST_H_
#define GAME_OV020_REQUEST_H_

#include "types.h"

void Ov020_ActivatePlayerRequest(void);
void Ov020_RequestCardListChoice(int player, int effectId, int value);
void Ov020_RequestCardPrompt(int player, int effectId);
void Ov020_RequestCardPromptWithValue(int player, int effectId, int value);
void Ov020_RequestChooseEffectTarget(int player, int effectId, int value);
void Ov020_RequestChooseHandCard(int player, int effectId);
void Ov020_RequestChooseOtherHandCard(int player, int effectId, int reveal);
void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
void Ov020_RequestDDDesignatorHandChoice(int player, int effectId, int declaredId);
void Ov020_RequestDamageStep(u32 markAttackUsed);
void Ov020_RequestDieRoll(int player, int slot);
void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);
void Ov020_RequestGraveCardChoice(int player, int effectId, int filter);
void Ov020_RequestMonsterType(int player, int effectId);
void Ov020_RequestNumber(int player, int effectId, int amount);
void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
void Ov020_RequestRandomHandIndexOrRemoval(int player, int removeCount);
void Ov020_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);
void Ov020_RequestShowOtherDeck(int player);
void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);
void Ov020_StartPlayerRequestWithValues(int player, int kind, void *values, int count);

#endif /* GAME_OV020_REQUEST_H_ */
