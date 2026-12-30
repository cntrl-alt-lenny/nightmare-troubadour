#ifndef GAME_OV020_AI_EVENT_H_
#define GAME_OV020_AI_EVENT_H_

#include "../game/ov020_effect.h"
#include "game/types.h"

/* Kuriboh and Sebek's Blessing use the low half of the event value. */
typedef struct {
    u16 unk00;
    u16 player : 1;
    u16 : 15;
    char unk04[0x10];
    u32 amount : 16;
    u32 : 16;
} Ov020AmountEffect;

int Ov020_AiCanAffordChainEnergy(int player);
int Ov020_AiHasFittingOpposingSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiIsFirstTargetOrBroadThreat(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiRepliesToOpposingCard(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiShouldEquipOpposingMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious);

#endif /* GAME_OV020_AI_EVENT_H_ */
