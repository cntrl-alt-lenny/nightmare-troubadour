/* The player row and its twelve slots. */
#ifndef GAME_OV020_PLAYER_H_
#define GAME_OV020_PLAYER_H_

#include "ov020_card_word.h"

/* The older field names remain aliases for files that still use them. */
typedef struct Ov020Slot {
    Ov020CardWord card;
    u16 serial;                     /* 0x04: counts up with every card placed */
    union { u16 battlePosition; u16 value; }; /* 0x06 */
    union { u16 faceUp; u16 active; }; /* 0x08 */
    u16 chain;                      /* 0x0a: first entry in Ov020Duel.nodes */
    u32 counter;                    /* 0x0c */
    u32 flags;                      /* 0x10 */
} Ov020Slot;                        /* 0x14 bytes */

typedef struct {
    int lifePoints;
    int nextIndex;                  /* 0x004: number for the next new copy */
    int lastIndex;                  /* 0x008: the last number of the starting cards */
    u32 handCount;                  /* 0x00c */
    u32 deckCount;                  /* 0x010 */
    u32 graveCount;                 /* 0x014 */
    u32 extraCount;                 /* 0x018 */
    u32 removedCount;               /* 0x01c */
    int failedDraw;                 /* 0x020: tried to draw from an empty deck */
    char pad24[4];
    int matchWinCard;               /* 0x028: lethal direct attack, checked for result 8 */
    int result;                     /* 0x02c: how the player won */
    Ov020Slot slots[12];            /* 0x030 */
    Ov020CardWord hand[80];         /* 0x120 */
    Ov020CardWord deck[80];         /* 0x260 */
    Ov020CardWord extra[30];        /* 0x3a0 */
    Ov020CardWord grave[110];       /* 0x418 */
    Ov020CardWord removed[110];     /* 0x5d0 */
    u16 removedValues[112];         /* 0x788: one for each removed card */
} Ov020Player;                      /* 0x868 bytes */

#endif
