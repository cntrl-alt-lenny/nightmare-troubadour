#ifndef GAME_CARD_STATS_H_
#define GAME_CARD_STATS_H_

#include "game/types.h"

extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDefence(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern u32 Card_GetIcon(int id);
extern u32 Card_GetLevel(int id);
/* Packs start at 1. Return zero for a card without a pack. */
extern u32 Card_GetPack(int id);
extern u16 Card_GetSortOrder(int id);
extern u32 Card_GetType(int id);
extern int Card_HasSameName(int first, int second);
extern void *Card_LoadSmallPicture(int id);

#endif /* GAME_CARD_STATS_H_ */
