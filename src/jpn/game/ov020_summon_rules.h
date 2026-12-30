/* Check summon permissions, available zones and tribute requirements. */
#ifndef GAME_OV020_SUMMON_RULES_H_
#define GAME_OV020_SUMMON_RULES_H_

#include "ov020_card_word.h"

int func_ov020_021c04cc(int a, int b);
int Ov020_CanSpecialSummon(int player);
int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
int func_ov020_021c2e14(int player, int cardPlayer, int index);
int Ov020_CanTribute(int tributingPlayer, int player, int slot);
int func_ov020_021c1568(int player, int slotPlayer, int slot);
int Ov020_GetSpecialSummonMask(int player, int copy);
int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);

#endif /* GAME_OV020_SUMMON_RULES_H_ */
