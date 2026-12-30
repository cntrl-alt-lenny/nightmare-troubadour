#ifndef GAME_DECK_H_
#define GAME_DECK_H_

#include "game/types.h"

enum { DECK_COUNT = 145, DECK_NAME_BASE = 0x8ca };

extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);   /* copy the deck */

extern void Recipe_SetAvailable(int group, int index, int available);

#endif /* GAME_DECK_H_ */
