/* Records of overlay 20 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV020_SHARED_H_
#define GAME_OV020_SHARED_H_

#include "game/types.h"
#include "../game/ov020_board.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_effect.h"

/* data_ov020_0227d460 */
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

/* data_ov020_0227d478 */
typedef struct Ov020_0227f858 {
    int step;
    int substep;
    int unk8;
    u8 padC[4];
    int unk10;
    int unk14;
    int unk18;
    int unk1c, unk20;
    int unk24[5];
    u8 pad38[4];
    int unk3c;
    int unk40;
    u8 pad44[4];
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
} Ov020_0227f858;                   /* 0x60 bytes */

/* data_ov020_022810c8 */
typedef struct Ov020_022834ac {
    u16 active;
    Ov020BoardWord selection;
    int keys[5];
    u32 ages[5];
    int actions[5], unk40[5], unk54[5];
    int current, pressed, timer;
    u16 unk74[16];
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

/* data_ov020_022806e8 */
typedef struct Ov020_02282ac8 {
    int step;
    u32 unk4;
    u8 pad8[0x7c];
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

/* data_ov020_0227fc14 */
typedef struct Ov020_02281ff4 {
    u16 unk0_0 : 2;
    u16 unk0_2 : 14;
} Ov020_02281ff4;                   /* 0x2 bytes */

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

/* The player and slot label starts two bytes into the first chain link. */
typedef struct {
    u16 player : 1, slot : 5, : 10;
    u8 pad2[sizeof(Ov020Effect) - sizeof(u16)];
} Ov020LinkLocation;

extern Ov020LinkLocation data_ov020_0227e196[];

/* data_ov020_0227e294 */
typedef struct Ov020EffectChain {
    u8 pad0[0x80];
    u16 count;
    u16 unk82;
} Ov020EffectChain;                 /* 0x84 bytes */

extern Ov020EffectChain data_ov020_0227e294;

/* data_ov020_0227bcc4 */
typedef struct Ov020_0227e068 {
    u32 unk0_0 : 13;
    u32 unk0_13 : 13;
    u32 unk0_26 : 6;
} Ov020_0227e068;                   /* 0x4 bytes */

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

typedef struct Ov020_022544b4 {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020_022544b4;                   /* 0x4 bytes */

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
    struct Script *script;
    u8 pad4[0x30];
    Ov020Entry entries[8];
} Ov020Entries;                     /* 0x174 bytes */

typedef struct Ov020_02276504 {
    short id;
    u8 pad2[6];
    short unk8, unka, unkc, unke, unk10, unk12;
} Ov020_02276504;                   /* 0x14 bytes */

typedef struct Ov020_02276474 {
    short id;
    u8 unk2, unk3, unk4, unk5;
    u16 flags;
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

/* data_ov020_0227fe1a */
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

extern Ov020_0227654c data_0206a330[];
extern Ov020_02276474 data_0206a390[];
extern Ov020_02276504 data_0206b150[];
extern Ov020FusionRecipe data_ov020_0227baa0[];
extern Ov020_0227e068 data_ov020_0227bcc4[];
extern Ov020Summon data_ov020_0227d460;
extern Ov020_0227f858 data_ov020_0227d478;
extern Ov020_02282ac8 data_ov020_022806e8;
extern Ov020_022834ac data_ov020_022810c8;

#endif /* GAME_OV020_SHARED_H_ */
