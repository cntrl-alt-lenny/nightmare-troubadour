#ifndef GAME_OV020_TURN_VIEW_H_
#define GAME_OV020_TURN_VIEW_H_

#include "types.h"

struct Ov020Effect;

/* Some functions address the duel through a label 0x1000 bytes into it.
 * The offsets here are relative to that label, not the start of Ov020Duel. */
typedef struct {
    char unk00[0x9a8];
    u32 randomSeed;
    int unk9ac;
    int turnPlayer;                 /* 0x9b0 */
    u32 turnCount;
    int phase;
    char unk9bc[0xc];
    int linked;                     /* 0x9c8 */
    char unk9cc[0x1c];
    u32 scanIndex;
    char unk9ec[0x1c];
    int selectedId, selectedCopy;   /* 0xa08 */
    int selectionKind, unka14;
    int selectionDone;
    int actionRunning;
    int selectedAction;
    int unka24;
    int selectionPlayer;
    int selectedPlayer;
    u32 selectedArea;
    int selectedIndex;
    char unka38[0x8];
    int (*slotTest)(struct Ov020Effect *, int player, int slot);
    char unka44[0xc];
    int requestPlayer;
    u32 requestKind;
    char unka58[0x24];
} Ov020TurnView;

extern Ov020TurnView data_ov020_0228204c;

#endif
