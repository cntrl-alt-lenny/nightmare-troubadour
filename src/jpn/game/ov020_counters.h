/* Count counters on cards and check their limits. */
#ifndef GAME_OV020_COUNTERS_H_
#define GAME_OV020_COUNTERS_H_

int Ov020_CountSpellCountersOf(int player);
int func_ov020_021bb8ac(int player, int slot);
/* Return zero for a card without a counter limit. */
int Ov020_GetSlotSpellCounterCount(int player, int slot);

#endif /* GAME_OV020_COUNTERS_H_ */
