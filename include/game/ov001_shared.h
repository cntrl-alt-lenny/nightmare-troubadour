/* Records of overlay 1 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV001_SHARED_H_
#define GAME_OV001_SHARED_H_

#include "types.h"
#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"

typedef struct Ov001_022631e8Part188 {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
} Ov001_022631e8Part188;            /* 0x4 bytes */

typedef struct Ov001_02261968_2 {
    u8 language;
    char string[0xff];
} Ov001_02261968_2;                 /* 0x100 bytes */

typedef struct Ov001_02261968 {
    char unk0;
    u8 pad1[3];
    Ov001_02261968_2 unk4;
} Ov001_02261968;                   /* 0x104 bytes */

typedef struct Ov001_022631e8Part19C {
    Ov001_02261968 unk0[0x1e];
} Ov001_022631e8Part19C;            /* 0x1e78 bytes */

typedef struct Ov001DeckSlot {
    union {
        int unk0;
        struct {
            int unk0_0 : 8;
            u32 unk0_8 : 1;
            u32 unk0_9 : 1;
            u32 unk0_10 : 8;
        };
    };
    union {
        DeckRecord unk4;
        struct {
            u8 pad4_1[1];
            char unk5[0xff];
        };
    };
} Ov001DeckSlot;                    /* 0x104 bytes */

typedef struct Ov001_02260174 {
    int unk0;
    u8 pad4[0x1b4];
    int unk1b8;
    u8 pad1BC[0x290];
    u8 unk44c;
} Ov001_02260174;                   /* 0x450 bytes */

typedef struct Ov001_022631e8PartA3C8 {
    Ov001_02260174 unk0[6];
} Ov001_022631e8PartA3C8;           /* 0x19e0 bytes */

typedef struct Ov001CardPicture {
    Ov000Object unk0;
    int unkdc;
    u16 unke0;
    u16 unke2;
    u32 unke4 : 8;
    u32 unke5 : 8;
    u32 unke6 : 8;
    u32 unke7_0 : 1;
    u32 unke7_1 : 1;
} Ov001CardPicture;                 /* 0xe8 bytes */

/* data_ov001_022631e8 */
typedef struct Ov001_022631e8 {
    int unk0;
    int *unk4;
    u8 pad8[4];
    int unkc;
    u8 pad10[0x178];
    union {
        Ov000_02279324 unk188;
        Ov001_022631e8Part188 unk188_;
    };
    u8 pad198[4];
    union {
        Ov001_022631e8Part19C unk19c[2];
        Ov001DeckSlot unk19C[2][0x1e];
    };
    u8 pad3E8C[0xc4];
    Ov001CardPicture unk3f50[0x6e];
    u8 padA300[0x48];
    int unka348;
    u8 padA34C[0x10];
    u8 unka35c[2];
    u8 padA35E[6];
    int unka364;
    int unka368;
    int unka36c;
    int unka370;
    int unka374;
    int unka378;
    u8 padA37C[4];
    int unka380;
    u8 padA384[0x44];
    Ov001_022631e8PartA3C8 unka3c8;
    u8 padBDA8[0xa4];
    TextState unkbe4c;
    u8 padBE80[4];
    u32 unkbe84;
    u32 unkbe88;
    u32 unkbe8c;
    u32 unkbe90;
    u32 unkbe94;
    unsigned int unkbe98;
    u32 unkbe9c;
} Ov001_022631e8;                   /* 0xbea0 bytes */

typedef struct Ov001_02261428 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Ov001_02261428;                   /* 0x8 bytes */

/* data_ov001_022661e8 */
typedef struct Ov001_022661e8 {
    u8 pad0[0xe8c];
    int unke8c;
} Ov001_022661e8;                   /* 0xe90 bytes */

typedef struct Ov001_022613a4 {
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
} Ov001_022613a4;                   /* 0xc bytes */

typedef struct Ov001_02261428_2 {
    u16 unk0;
    u16 unk2;
} Ov001_02261428_2;                 /* 0x4 bytes */

/* data_ov001_0226d1e8 */
typedef struct Ov001_0226d1e8 {
    u8 pad0[0x364];
    int unk364;
    u8 pad368[8];
    int unk370;
} Ov001_0226d1e8;                   /* 0x374 bytes */

extern Ov001_022631e8 data_ov001_022631e8;
extern Ov001_022661e8 data_ov001_022661e8;
extern Ov001_0226d1e8 data_ov001_0226d1e8;

#endif /* GAME_OV001_SHARED_H_ */
