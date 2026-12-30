#ifndef GAME_OV020_TURN_VIEW_H_
#define GAME_OV020_TURN_VIEW_H_

#include "game/types.h"

struct Ov020Effect;

/* Some functions address the duel through a label 0x1000 bytes into it.
 * The offsets here are relative to that label, not the start of Ov020Duel. */
typedef struct {
    char unk00[0x9a8];
    u32 randomSeed;
    int serial;
    int turnPlayer;                 /* 0x9b0 */
    u32 turnCount;
    u32 phase;
    int unk9bc;
    int winner;                     /* 0x9c0 */
    int puzzle;
    int linked;                     /* 0x9c8 */
    int unk9cc;
    int linkEnded;
    int idle;
    int duelStep;
    int turnStep;
    u32 stepState;
    u32 phaseSubstep;
    u32 scanIndex;
    u32 battleStep;
    int battleStepState;            /* 0x9f0 */
    int unk9f4;
    int unk9f8;
    int recheckField;
    int unka00;
    int dialogResult;
    int selectedId, selectedCopy;   /* 0xa08 */
    int selectionKind, selectionActive;
    int selectionDone;
    int actionRunning;
    int selectedAction;
    int actionState;
    int selectionPlayer;
    int selectedPlayer;
    u32 selectedArea;
    int selectedIndex;
    int actionSlot;                 /* 0xa38 */
    union { int unka3c, actionBlockReason; };
    union {
        int (*filter)(int player, int area, int index); /* kinds 7 and 9 */
        int (*slotTest)(struct Ov020Effect *, int player, int slot); /* kinds 8 and 10 */
    };
    int unka44;
    int requestRemote;              /* 0xa48 */
    int requestActive;
    int requestPlayer;
    u32 requestKind;
    int requestState;
    u16 unka5c[8];
    u16 replyValues[8];
} Ov020TurnView;

extern Ov020TurnView data_ov020_0227f9cc;

#endif
