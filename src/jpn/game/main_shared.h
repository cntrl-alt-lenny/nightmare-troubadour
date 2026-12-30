/* Records of the main program that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_MAIN_SHARED_H_
#define GAME_MAIN_SHARED_H_

#include "game/types.h"

/* data_02095644 */
typedef struct HeapInfo {
    u8 pad0[0x2c];
    void *unk2c;
} HeapInfo;                         /* 0x30 bytes */

/* data_02093460 */
typedef struct Main_02094d80 {
    int unk0;
    int unk4;
    u8 pad8[0xa4];
    u16 unkAC[0x1e];
} Main_02094d80;                    /* 0xe8 bytes */
extern Main_02094d80 data_02093460[2];

typedef struct Main_02094e60 {
    u8 pad0[0x14];
    u16 card;
} Main_02094e60;

extern Main_02094e60 data_02093540;

/* data_02093340 */
typedef struct Main_02094c60 {
    u8 pad0[0x40];
    u16 unk40, unk42;
    u16 unk44;
    u16 unk46;
} Main_02094c60;                    /* 0x48 bytes */

typedef struct Main_0201c010 {
    int x;
    int y;
} Main_0201c010;                    /* 0x8 bytes */

typedef struct DeckRecordPart18 {
    u32 unk0;
    int unk4;
    u8 pad8[0xe0];
} DeckRecordPart18;                 /* 0xe8 bytes */

typedef struct DeckRecord {
    char unk0[0x18];
    union {
        DeckRecordPart18 unk18;
        char unk18_[0xe8];
    };
} DeckRecord;                       /* 0x100 bytes */

/* The current entry at data_02095690 + 0x3c0, also copied by func_020136dc.
 * The two five-bit values are read as signed in the scene tests. */
typedef struct Main_020192dc {
    int unk0, unk4;
    u32 unk8_0 : 4, : 28;
    int unkc;
    union {
        u8 unk10;
        struct { u32 unk10_0 : 8, unk10_8 : 16, unk10_24 : 6, : 2; };
    };
    u16 unk14, unk16;
    union {
        struct { u32 unk18_0 : 1, unk18_1 : 1, unk18_2 : 5, unk18_7 : 5, : 20; };
        struct { s32 : 2, signed2 : 5, signed7 : 5, : 20; };
    };
} Main_020192dc;                    /* 0x1c bytes */

typedef struct PaletteProxy {
    int unk0[5];
} PaletteProxy;                     /* 0x14 bytes */

/* func_02019038 clears the whole state and sets unkc in all 40 entries. */
typedef struct {
    u32 unk0_0 : 4, : 28;
    int unk4, unk8;
    short unkc;
    u16 unke;
    u32 unk10_0 : 1, unk10_1 : 8, : 23;
    u8 unk14[4];
} MainEntry;                        /* 0x18 bytes */

typedef struct {
    u32 unk0_0 : 1, unk0_1 : 1, unk0_2 : 6, : 24;
} MainFlags;

typedef struct Main_02019a88 {
    MainEntry entries[40];
    Main_020192dc unk3c0;
    MainFlags unk3dc[37];           /* counted by func_02019638 */
    u8 pad470[0xc];
    union {
        struct { u32 unk47c_0 : 4, unk47c_4 : 8, unk47c_12 : 4, : 16; };
        struct { u16 pad47c; u8 unk47e, pad47f; };
    };
    union {
        u32 word480;
        struct { u16 unk480; s8 unk482, pad483; };
        struct { u32 unk480_0 : 16, : 8, unk480_24 : 1, : 7; };
    };
    u32 unk484;
    union {
        u32 unk488;
        struct { u32 unk488_0 : 1, unk488_1 : 1, unk488_2 : 4, : 26; };
    };
    u32 unk48c;
    union {
        u32 unk490;
        struct {
            u32 unk490_0 : 1, unk490_1 : 1, unk490_2 : 1, unk490_3 : 1;
            u32 unk490_4 : 1, unk490_5 : 1, unk490_6 : 1, unk490_7 : 1, : 24;
        };
    };
    union {
        u32 unk494;
        struct {
            u32 unk494_0 : 1, unk494_1 : 1, unk494_2 : 1, unk494_3 : 1;
            u32 unk494_4 : 1, unk494_5 : 1, unk494_6 : 1, unk494_7 : 1;
            u32 unk494_8 : 1, unk494_9 : 1, unk494_10 : 1, unk494_11 : 1;
            u32 unk494_12 : 1, unk494_13 : 1, unk494_14 : 2, unk494_16 : 1, : 1;
            u32 unk494_18 : 1, unk494_19 : 1, unk494_20 : 2, unk494_22 : 1, unk494_23 : 1, : 8;
        };
    };
    u32 pad498;
    int unk49c, unk4a0, unk4a4, unk4a8, unk4ac, unk4b0;
    u32 unk4b4, unk4b8;
    int unk4bc;
} Main_02019a88;                    /* 0x4c0 bytes */

extern Main_02019a88 data_02095690;

/* data_0206b440 */
typedef struct Main_0206c0e0 {
    short id;
    short unk2;
    short unk4;
    u8 pad6[0xc];
    short unk12;
    u8 pad14[2];
    unsigned short unk16;
} Main_0206c0e0;                    /* 0x18 bytes */

typedef struct PaletteData {
    int unk0;
    int unk4;
    int unk8;
} PaletteData;                      /* 0xc bytes */

/* data_02095b88 */
typedef struct Main_020974a8 {
    u8 pad0[0xf4];
    u16 unkf4;
} Main_020974a8;                    /* 0xf6 bytes */

extern Main_0206c0e0 data_0206b440[];
extern Main_02094c60 data_02093340;
extern HeapInfo data_02095644;
extern Main_0201c010 data_ov014_02274aa4[];

typedef struct {
    u16 unk0, unk2, unk4, unk6;
    char pad8[2];
    u16 unka, unkC, unke;
    char pad10[2];
    u16 unk12, unk14, unk16, unk18;
    char pad1a[2];
} UnkStruct_0206130c; /* 0x1c */

typedef struct {
    char pad0[4];
    u8 unk4[12];
} UnkStruct_02060d1c;

extern UnkStruct_0206130c data_020605e0[];
extern UnkStruct_02060d1c data_0205fff0[];

typedef struct {
    int unk0, unk4;
} UnkOffsets_021ab294;

typedef struct {
    UnkOffsets_021ab294 *unk0;
    char *unk4, *unk8;
} UnkStruct_021ab294;

extern UnkStruct_021ab294 *data_021a98d4;

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkStruct_0206176c_14;

typedef struct {
    u16 unk0[5];
    u16 unka[5];
    UnkStruct_0206176c_14 unk14[3];
} UnkStruct_0206176c;

typedef struct {
    unsigned int unk0 : 16;
    unsigned int unk2 : 16;
} UnkStruct_02018270;

typedef struct {
    u8 unk0[0x10];
    u8 unk10[0x10];
    char pad20[0x20];
    u8 unk40[0x10];
} UnkStruct_02060f9c;

extern UnkStruct_02060f9c data_02060270[];
UnkStruct_0206176c *func_020198a4(int id);
void func_02018068(int arg0, int arg1, UnkStruct_02018270 *arg2, int *arg3);

#endif /* GAME_MAIN_SHARED_H_ */
