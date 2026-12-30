/* Queue duel commands for flags, effects, counters and life points. */
#ifndef GAME_OV020_QUEUE_H_
#define GAME_OV020_QUEUE_H_

#include "game/types.h"

void Ov020_QueueChangeCappedCounters(int player, int slot, int change);
/* Store the command and three arguments as four halfwords. */
void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
/* Attach the source card to the target slot with link kind 10. */
void Ov020_QueueEquipLink(int player, u16 source, u16 target);
void Ov020_QueueLinkSlots(int player, u16 source, u16 target, int kind);
void func_ov020_021d3c64(int player, int index, int checkFlip, int card, int extra);
void Ov020_QueueGainLifePoints(int side, int amount);
void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);
/* This loss of life points is not a cost. */
void Ov020_QueueLoseLifePointsKindThree(int player, int amount);
void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);
void Ov020_QueueSetDuelFlag(int bit, int val);
void Ov020_QueueSetHandOpen(int player, int open);
void Ov020_QueueSetLifePoints(int player, int lifePoints);
void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
void Ov020_QueueSetSlotCounter(int player, int slot, int value);
void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
void Ov020_QueueUpdateEffectNode(int player, int slot, int node, u16 kind, u16 value);
void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

#endif /* GAME_OV020_QUEUE_H_ */
