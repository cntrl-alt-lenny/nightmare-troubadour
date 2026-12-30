/* Records of overlay 20 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV020_SHARED_H_
#define GAME_OV020_SHARED_H_

#include "types.h"
#include "game/ov020_card_word.h"
#include "game/ov020_effect.h"

/* data_ov020_0228204c */
typedef struct Ov020DuelView {
    u8 pad0[0x9a8];
    int unk9A8;
    int unk9AC;
    int turnPlayer;
    int turnCount;
    int phase;
    u8 pad9BC[4];
    int winner;
    int unk9C4;
    int linked;
    u8 pad9CC[0xc];
    int duelStep;
    int unk9DC;
    int stepState;
    u8 pad9E4[4];
    u32 unk9E8;
    int unk9EC;
    int unk9F0;
    u8 pad9F4[0x10];
    int dialogResult;
    u32 selectedId;
    int selectedCopy;
    int unkA10;
    int unkA14;
    int selectionDone;
    int actionRunning;
    int unkA20;
    int actionState;
    int selectionPlayer;
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
    int actionSlot;
    int unkA3C;
    int unkA40;
    u8 padA44[4];
    int unka48;
    int unka4c;
    int unka50;
    int unka54;
    int unka58;
} Ov020DuelView;                    /* 0xa5c bytes */

/* data_ov020_02280574 */
typedef struct Ov020QueuedEffect {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    union {
        u16 copyFlags;
        struct {
            u16 : 5;
            u16 copy : 8;
        };
    };
    u8 pad8[0xc];
    u32 value;
} Ov020QueuedEffect;                /* 0x18 bytes */

/* gOv020_Chain */
typedef struct Ov020_02280274 {
    Ov020QueuedEffect pending[0x30];
    u8 pad480[4];
    Ov020Effect *unk484;
    u32 pendingCount;
    int unk48C;
    int unk490;
    int unk494;
    int unk498;
    u8 pad49C[4];
    int resolveResult;
    int targetIndex;
    int unk4a8;
    int startState;
    int choiceState;
    int unk4b4;
    u8 pad4B8[4];
    int unk4bc;
    u8 pad4C0[8];
    u32 unk4C8;
    u8 pad4CC[4];
    u8 unk4D0[0x20];
    u8 pad4F0[0x8c];
    int unk57C;
    u8 pad580[0x14];
    int unk594;
    int unk598;
    int unk59C;
    int unk5A0;
    int unk5a4[3];
    int unk5B0[3];
} Ov020_02280274;                   /* 0x5bc bytes */

/* gOv020_Duel_DeckCount */
typedef struct Ov020PlayerCount {
    u32 count;
    u8 pad4[0x7c8];
} Ov020PlayerCount;                 /* 0x7cc bytes */

/* data_ov020_02282a4c */
typedef struct Ov020_02282a4c {
    u8 pad0[0x5c];
    u16 unk5C;
    u16 unk5e;
    u8 pad60[0xc];
    u16 unk6c;
    u16 unk6E;
    u16 unk70;
    u16 unk72;
} Ov020_02282a4c;                   /* 0x74 bytes */

/* data_ov020_0227f840 */
typedef struct Ov020Summon {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u16 unk4;
    u16 unk6;
    u8 count;
    u8 unk9[3];
    u16 unkC[3];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 1;
    u16 unk12_3 : 1;
    u16 unk12_4 : 1;
    u16 unk12_5 : 1;
    u16 unk12_6 : 3;
    u16 unk12_9 : 7;
    u8 phase;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} Ov020Summon;                      /* 0x18 bytes */

/* data_ov020_0227f858 */
typedef struct Ov020_0227f858 {
    int step;
    int substep;
    int unk8;
    u8 padC[4];
    int unk10;
    int unk14;
    int unk18;
    u8 pad1C[8];
    int unk24[5];
    u8 pad38[8];
    int unk40;
    u8 pad44[4];
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    u8 pad58[4];
    int unk5C;
} Ov020_0227f858;                   /* 0x60 bytes */

/* data_ov020_022834ac */
typedef struct Ov020_022834ac {
    u16 active;
    u16 unk2_0 : 1;
    u16 area : 5;
    u16 unk2_6 : 10;
    int unk4[5];
    u8 pad18[0x14];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
    char unk74[0x20];
} Ov020_022834ac;                   /* 0x94 bytes */

/* gOv020_Chain_EventDetails */
typedef struct Ov020_02280764 {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} Ov020_02280764;                   /* 0x4 bytes */

/* data_ov020_02282ac8 */
typedef struct Ov020_02282ac8 {
    u8 pad0[0x84];
    u32 unk84;
    u32 unk88;
    u32 unk8c;
    u32 unk90;
    u32 unk94;
    u32 unk98;
    u32 unk9c;
    u32 unka0;
    int unkA4;
    int unkA8;
    int unkAC;
} Ov020_02282ac8;                   /* 0xb0 bytes */

/* data_ov020_02281ff4 */
typedef struct Ov020_02281ff4 {
    u16 unk0_0 : 2;
    u16 unk0_2 : 14;
} Ov020_02281ff4;                   /* 0x2 bytes */

/* gOv020_SavedBattleSlots */
typedef struct Ov020_0227f9c0 {
    union {
        struct {
            u32 id : 13;
            u32 player : 1;
            u32 : 7;
            u32 unk0_21 : 1;
            u32 unk0_22 : 10;
        };
        Ov020CardWord card;
    };
    u8 pad4[4];
    int unk8;
    int unkC;
    u8 pad10[4];
    u32 unk14;
} Ov020_0227f9c0;                   /* 0x18 bytes */

typedef struct Ov020_021d4b3c {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020_021d4b3c;                   /* 0x10 bytes */

typedef struct Ov020FusionRecipe {
    u16 id;
    u16 materials[3];
} Ov020FusionRecipe;                /* 0x8 bytes */

typedef struct Ov020EffectPoint {
    int x;
    int y;
    int z;
} Ov020EffectPoint;                 /* 0xc bytes */

/* data_ov020_0227ff30 */
typedef struct Ov020_0227ff30 {
    u8 pad0[0x300];
    union {
        u32 unk300;
        struct {
            u32 : 6;
            u32 unk300_6 : 1;
            u32 : 13;
            int unk300_20 : 4;
        };
    };
    u8 pad304[0x3b];
    u8 unk33f;
} Ov020_0227ff30;                   /* 0x340 bytes */

/* data_ov020_0227f948 */
typedef struct Ov020_0227f948 {
    int player;
    int slot;
    int unk8;
    int copy;
    u8 pad10[0xc];
    int destroy;
    u8 pad20[8];
} Ov020_0227f948;                   /* 0x28 bytes */

typedef struct Ov020_021f0114 {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020_021f0114;                   /* 0x18 bytes */

typedef struct Ov020_0226a7bc {
    u8 pad0[0x2c];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
} Ov020_0226a7bc;                   /* 0x74 bytes */

/* data_ov020_02280674 */
typedef struct Ov020EffectChain {
    u8 pad0[0x80];
    u16 count;
} Ov020EffectChain;                 /* 0x82 bytes */

/* data_ov020_0227e068 */
typedef struct Ov020_0227e068 {
    u32 unk0_0 : 13;
    u32 unk0_13 : 13;
    u32 unk0_26 : 6;
} Ov020_0227e068;                   /* 0x4 bytes */

/* gOv020_AreaActions */
typedef struct Ov020_0227c560 {
    int unk0;
    u8 pad4[0xc];
} Ov020_0227c560;                   /* 0x10 bytes */

typedef struct Ov020_021e7798 {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020_021e7798;                   /* 0x18 bytes */

typedef struct Ov020_021bec00 {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 unk8[3];
} Ov020_021bec00;                   /* 0xe bytes */

typedef struct Ov020_CanActivateMiracleDigRecord {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020_CanActivateMiracleDigRecord; /* 0x6 bytes */

typedef struct Ov020_021d5140 {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020_021d5140;                   /* 0x4 bytes */

typedef struct Ov020_022544b4 {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020_022544b4;                   /* 0x4 bytes */

typedef struct Ov020_02262278 {
    u8 pad0[4];
    int unk4;
    u32 unk8;
    u8 padC[0x10];
    int unk1c;
    u8 pad20[0x18];
    int unk38;
    int unk3c;
    u8 pad40[0x18];
    int *unk58;
} Ov020_02262278;                   /* 0x5c bytes */

typedef struct Ov020_02267cf0 {
    u8 pad0[0x5a0];
    int markCount;
    int markFade;
} Ov020_02267cf0;                   /* 0x5a8 bytes */

typedef struct Ov020_0227654c {
    short id;
    short unk2;
} Ov020_0227654c;                   /* 0x4 bytes */

typedef struct Ov020Entry {
    int unk0;
    u8 pad4[0x24];
} Ov020Entry;                       /* 0x28 bytes */

typedef struct Ov020Entries {
    u8 pad0[0x34];
    Ov020Entry entries[8];
} Ov020Entries;                     /* 0x174 bytes */

typedef struct Ov020_02276504 {
    short id;
    u8 pad2[0x12];
} Ov020_02276504;                   /* 0x14 bytes */

typedef struct Ov020_02276474 {
    short id;
    u8 pad2[6];
} Ov020_02276474;                   /* 0x8 bytes */

typedef struct Ov020_021d79ccPart14 {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} Ov020_021d79ccPart14;             /* 0x4 bytes */

typedef struct Ov020_021d79cc {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[5];
    u16 targetBase;
    Ov020_021d79ccPart14 summon;
} Ov020_021d79cc;                   /* 0x18 bytes */

typedef struct Ov020_02268c9c {
    int x;
    int y;
} Ov020_02268c9c;                   /* 0x8 bytes */

/* data_ov020_022821fa */
typedef struct Ov020_022821fa {
    u16 unk0;
    u8 pad2[6];
} Ov020_022821fa;                   /* 0x8 bytes */

typedef struct Ov020_021bc960 {
    union {
        struct {
            u32 id : 13;
            u32 copyLow : 1;
            u32 unk0_14 : 8;
            u32 copyHigh : 7;
            u32 unk0_29 : 3;
        };
        u32 unk0;
    };
    u8 pad4[4];
    int unk8;
    int unkC;
    u16 unk10;
    u16 chain;
    u32 unk14;
} Ov020_021bc960;                   /* 0x18 bytes */

typedef struct Ov020_021cdefc {
    u16 unk0_0 : 1;
    u16 unk0_1 : 5;
    u16 unk0_6 : 8;
    u16 unk0_14 : 1;
    u16 unk0_15 : 1;
} Ov020_021cdefc;                   /* 0x2 bytes */

extern Ov020_0227654c data_0206af70[];
extern Ov020_02276474 data_0206afd0[];
extern Ov020_02276504 data_0206bd90[];
extern Ov020FusionRecipe data_ov020_0227de44[];
extern Ov020_0227e068 data_ov020_0227e068[];
extern Ov020Summon data_ov020_0227f840;
extern Ov020_0227f858 data_ov020_0227f858;
extern Ov020_02282ac8 data_ov020_02282ac8;
extern Ov020_022834ac data_ov020_022834ac;

#endif /* GAME_OV020_SHARED_H_ */
