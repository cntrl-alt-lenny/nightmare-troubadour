#ifndef GAME_OV020_AI_EVENT_H_
#define GAME_OV020_AI_EVENT_H_

#include "game/ov020_effect.h"

int Ov020_AiCanAffordChainEnergy(int player);
int Ov020_AiHasFittingOpposingSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiIsFirstTargetOrBroadThreat(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiRepliesToOpposingCard(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiShouldEquipOpposingMonster(Ov020Effect *effect);

#endif /* GAME_OV020_AI_EVENT_H_ */
