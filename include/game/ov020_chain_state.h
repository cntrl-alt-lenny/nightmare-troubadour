#ifndef GAME_OV020_CHAIN_STATE_H_
#define GAME_OV020_CHAIN_STATE_H_

#include "game/types.h"
#include "ov020_effect.h"

enum { MAX_PENDING_EFFECTS = 32, MAX_CHAIN_LINKS = 16, MAX_EVENTS = 32 };

typedef struct {
    char unk00[0x484];
    Ov020Effect *effect;
    char unk488[0x18];
    int resolveResult;              /* 0x4a0: zero when finished */
    /* Each resolver uses the next two words for its own counters or choices. */
    union { int targetIndex; u32 resolveFlags; };
    int dieAttempt;
    int startState;
    char unk4b0[0x18];
    u32 eventCount;
    int unk4cc;
    u8 events[MAX_EVENTS];          /* 0x4d0 */
    u32 details[MAX_EVENTS];        /* 0x4f0 */
    char unk570[0x2c];
    u32 index;                      /* number chosen, then next material to move */
    char unk5a0[0x1c];
} Ov020Chain;

extern Ov020Chain gOv020_Chain;

#endif
