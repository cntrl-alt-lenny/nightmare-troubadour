#ifndef GAME_CARD_DATA_H_
#define GAME_CARD_DATA_H_

#include "game/types.h"
#include "card_files.h"

/* CARD_IntID maps a card number to a row. Row zero is the fallback. The two
 * combat values in each row count tens, with all nine bits set for "?". */
enum { CARD_FIRST_ID = 4000, CARD_STAT_UNKNOWN = 0x1ff };

/* func_02027eb8 installs and clears the caller's 0x3c-byte table. */
extern CardFiles *gCardData;

extern u16 Card_GetIndex(int id);
extern u32 Card_GetId(int index);
extern CardRecord *Card_GetData(int id);
extern char *Card_GetName(int id);
extern u32 Card_GetKind(int id);
extern u32 Card_GetAttribute(int id);
extern int Card_GetFrame(int id);

extern u8 func_020275d8(int id);

#endif /* GAME_CARD_DATA_H_ */
