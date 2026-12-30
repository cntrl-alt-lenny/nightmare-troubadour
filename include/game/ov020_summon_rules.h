/* Check summon permissions, available zones and tribute requirements. */
#ifndef GAME_OV020_SUMMON_RULES_H_
#define GAME_OV020_SUMMON_RULES_H_

#include "ov020_card_word.h"
#include "ov020_effect.h"

int Ov020_CanSpecialSummon(int player); /* calls Ov020_CanSpecialSummonExceptSource */
int Ov020_CanTribute(int tributingPlayer, int player, int slot);
int func_ov020_021c3768(int player, int slotPlayer, int slot);
int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);

#endif /* GAME_OV020_SUMMON_RULES_H_ */
