/* Count counters on cards and check their limits. */
#ifndef GAME_OV020_COUNTERS_H_
#define GAME_OV020_COUNTERS_H_

#include "ov020_effect.h"

int Ov020_CountSpellCountersOf(int player);
/* Return zero for a card without a counter limit. */
int Ov020_GetSlotSpellCounterCount(int player, int slot);

#endif /* GAME_OV020_COUNTERS_H_ */
