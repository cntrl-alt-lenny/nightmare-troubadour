/* Ask a player for a choice and read the reply. */
#ifndef GAME_OV020_REQUEST_H_
#define GAME_OV020_REQUEST_H_

#include "types.h"

void Ov020_RequestCardListChoice(int player, int effectId, int value);
void Ov020_RequestCardPrompt(int player, int effectId);
void Ov020_RequestChooseOtherHandCard(int player, int effectId, int reveal);
void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);
void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
void Ov020_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);
void Ov020_RequestShowSelection(int player, int effectId, int selection);
void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

#endif /* GAME_OV020_REQUEST_H_ */
