/* Records of overlay 1 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV001_SHARED_H_
#define GAME_OV001_SHARED_H_

#include "types.h"
#include "game/main_shared.h"
#include "game/ov000_core.h"
#include "game/ov000_curve.h"
#include "game/named_deck.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"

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
        signed char index;
        struct {
            int unk0_0 : 8;
            u32 unk0_8 : 1;
            u32 unk0_9 : 1;
            u32 unk0_10 : 8;
        };
    };
    union {
        DeckRecord unk4;
        NamedDeck recipe;
        struct {
            u8 pad4_1[1];
            char unk5[0xff];
        };
    };
} Ov001DeckSlot;                    /* 0x104 bytes */

typedef struct Ov001_02260174 {
    Ov000Object objects[5];
    union { u8 unk44c; u8 counts[2]; };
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

typedef struct Ov001_022613a4 {
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
} Ov001_022613a4;                   /* 0xc bytes */

/* data_ov001_022631e8 */
typedef struct Ov001_022631e8 {
    int unk0;
    int *unk4;
    int unk8;
    int unkc;
    u8 pad10[0x28];
    union {
        CellAnimation *unk38[16];
        struct {
            CellAnimation *common[10];
            CellAnimation *unk60[6];
        };
    };
    u8 pad78[8];
    Ov000Button unk80[6];
    u8 padF8[0x90];
    Ov000Curve scroll;
    union {
        Ov001_022631e8Part19C unk19c[2];
        Ov001DeckSlot unk19C[2][0x1e];
    };
    int unk3e8c, unk3e90, unk3e94;
    u8 pad3E98[0xb8];
    Ov001CardPicture unk3f50[0x6e];
    u8 padA300[0x3c];
    Ov001_022613a4 unka33c;
    Ov001_022613a4 unka348;
    u8 padA354[8];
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
    int unka384;
    u8 padA388[0x40];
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
    int unke90;
    int unke94;
} Ov001_022661e8;                   /* 0xe98 bytes */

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
    int unk374;
    u8 pad378[0xb0c];
    int unke84;
} Ov001_0226d1e8;                   /* 0xe88 bytes */

typedef struct {
    u8 pad0[0xe84];
    int unke84;
    int unke88;
    int unke8c;
} Ov001_0226e1e8;

extern Ov001_0226e1e8 data_ov001_0226e1e8;
extern Ov001DeckSlot data_ov001_02263384[][30];
extern Ov001_022631e8 data_ov001_022631e8;
extern Ov001_022661e8 data_ov001_022661e8;
extern Ov001_0226d1e8 data_ov001_0226d1e8;
extern void func_ov001_0225fe48(int engine, CellAnimation *sprite, int firstFrame, int value, int x, unsigned int y, int width, int digits, int showZeros, int arg9, int arg10);
extern void func_ov001_02260314(Ov000Object *unused, int row, int x, int y, int width);
extern void func_ov001_02260390(Ov001_02260174 *unused0, int unused1, int value, int x, int y, int width, int digits, int pad);

extern CellAnimation *data_ov001_02263220[];

#endif /* GAME_OV001_SHARED_H_ */
