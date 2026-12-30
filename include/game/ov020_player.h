/* The player row and its twelve slots. */
#ifndef GAME_OV020_PLAYER_H_
#define GAME_OV020_PLAYER_H_

#include "game/types.h"
#include "ov020_card_word.h"

/* The older field names remain aliases for files that still use them. */
typedef struct Ov020Slot {
    Ov020CardWord card;
    u32 serial;                     /* 0x04: counts up with every card placed */
    union { int battlePosition; int value; }; /* 0x08 */
    union { int faceUp; int active; }; /* 0x0c */
    u16 counter;                    /* 0x10 */
    u16 chain;                      /* 0x12: first entry in Ov020Duel.nodes */
    u32 flags;                      /* 0x14 */
} Ov020Slot;                        /* 0x18 bytes */

typedef struct {
    int lifePoints;
    int nextIndex;                  /* 0x04: number for the next new copy */
    int lastIndex;                  /* 0x08: the last number of the starting cards */
    u32 handCount;                  /* 0x0c */
    u32 deckCount;                  /* 0x10 */
    u32 graveCount;                 /* 0x14 */
    u32 extraCount;                 /* 0x18 */
    u32 removedCount;               /* 0x1c */
    int unk20;
    int unk24;
    int unk28;
    union { int unk2c, result; };
    int unk30[2];
    Ov020Slot slots[12];            /* 0x38 */
    Ov020CardWord hand[80];         /* 0x158 */
    Ov020CardWord deck[80];         /* 0x298 */
    Ov020CardWord extra[15];        /* 0x3d8 */
    Ov020CardWord grave[95];        /* 0x414 */
    Ov020CardWord removed[95];      /* 0x590 */
    u16 removedValues[96];          /* 0x70c: one for each removed card */
} Ov020Player;                      /* 0x7cc bytes */

Ov020Slot *Ov020_GetSlot(int player, int slot);
/* The card id of a copy (index * 2 + player), wherever that copy is. */
int Ov020_GetCopyCardId(int copy);

#endif
