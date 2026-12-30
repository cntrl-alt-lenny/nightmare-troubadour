#ifndef GAME_CARD_DATA_H_
#define GAME_CARD_DATA_H_

#include "game/types.h"
#include "card_files.h"

/* CARD_IntID maps a card number to a row. Row zero is the fallback. The two
 * combat values in each row count tens, with all nine bits set for "?". */
enum { CARD_FIRST_ID = 4000, CARD_STAT_UNKNOWN = 0x1ff };

typedef struct PackFiles {
    int *words;
    char *names, *unk08;
} PackFiles;

typedef struct {
    char unk00[0xc];
} MonsterPictureEntry;
typedef struct MonsterPictures {
    MonsterPictureEntry *unk00;
} MonsterPictures;

/* The three callers supply their own storage independently. */
typedef struct {
    CardFiles *cards;
    char unk04[0x8];
} CardData;
extern CardData gCardData;

extern u16 Card_GetIndex(int id);
extern u32 Card_GetId(int index);
extern CardRecord *Card_GetData(int id);
extern char *Card_GetName(int id);
extern u32 Card_GetKind(int id);
extern u32 Card_GetAttribute(int id);
extern int Card_GetFrame(int id);

#endif /* GAME_CARD_DATA_H_ */
