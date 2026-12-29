/* Queue duel commands for flags, effects, counters and life points. */
#ifndef GAME_OV020_QUEUE_H_
#define GAME_OV020_QUEUE_H_

#include "types.h"

void Ov020_QueueChangeCappedCounters(int player, int slot, int change);
/* Store the command and three arguments as four halfwords. */
void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
/* Attach the source card to the target slot with link kind 10. */
void func_ov020_021d5ee8(int player, int index, int checkFlip, int card, int extra);
void Ov020_QueueGainLifePoints(int side, int amount);
void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
/* This loss of life points is not a cost. */
void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);
void Ov020_QueueSetHandOpen(int player, int open);
void Ov020_QueueSetLifePoints(int player, int lifePoints);
void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

#endif /* GAME_OV020_QUEUE_H_ */
