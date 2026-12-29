#ifndef GAME_OV020_AI_EVENT_H_
#define GAME_OV020_AI_EVENT_H_

#include "ov020_ai.h"

#include "ov020_event_detail.h"

typedef Ov020EventDetail Ov020AiEventDetail;

/* Kuriboh and Sebek's Blessing use the low half of the event value. */
typedef struct {
    u16 id;
    u16 player : 1;
    u16 : 15;
    char pad4[0x10];
    u32 amount : 16;
    u32 : 16;
} Ov020AmountEffect;

int Ov020_AiHasFittingOpposingSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiIsFirstTargetOrBroadThreat(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiRepliesToOpposingCard(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiShouldEquipOpposingMonster(Ov020Effect *effect);

#endif /* GAME_OV020_AI_EVENT_H_ */
