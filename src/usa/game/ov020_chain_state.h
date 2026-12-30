#ifndef GAME_OV020_CHAIN_STATE_H_
#define GAME_OV020_CHAIN_STATE_H_

#include "game/types.h"
#include "ov020_effect.h"

enum { MAX_PENDING_EFFECTS = 32, MAX_CHAIN_LINKS = 16, MAX_EVENTS = 32 };

typedef struct {
    Ov020Effect pending[MAX_PENDING_EFFECTS];
    Ov020Effect links[MAX_CHAIN_LINKS]; /* 0x300 */
    int count;                      /* 0x480: links remaining */
    Ov020Effect *effect;
    u32 pendingCount;
    int building;                   /* 0x48c: not 0 while effects join the chain */
    int buildState;
    int unk494;
    int resolving;
    int resolveState;
    int resolveResult;              /* 0x4a0: zero when finished */
    /* Each resolver uses the next two words for its own counters or choices. */
    union { int targetIndex, resolveValue; u32 resolveFlags; };
    union { int dieAttempt, resolveValue2; };
    int startState;
    int choiceState;
    int handlerState;
    int unk4b8;
    int recheckingSlot;             /* 0x4bc */
    int eventDepth;                 /* 0x4c0: nested groups collect events together */
    int eventGroup;
    u32 eventCount;
    int suppressEvents;
    u8 events[MAX_EVENTS];          /* 0x4d0 */
    u32 details[MAX_EVENTS];        /* 0x4f0 */
    int chainReplyState;            /* 0x570 */
    int eventReplyState;
    int replyPlayer;
    int awaitingReply;
    int hasReply;
    int unk584;
    int linkReplyState;
    int replyingToChain;
    int unk590;
    int fusionId;                   /* 0x594 */
    union { int materialCount; u32 required; }; /* how many cards the fusion takes */
    u32 index;                      /* number chosen, then next material to move */
    int blockSubstitutes;           /* 0x5a0: one of the chosen cards already is a substitute */
    int materialCodes[3]; /* 0x5a4: what is still needed */
    int chosenCopies[3];            /* 0x5b0: index * 2 + player */
} Ov020Chain;

extern Ov020Chain gOv020_Chain;

#endif
