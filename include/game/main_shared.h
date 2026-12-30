/* Records of the main program that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_MAIN_SHARED_H_
#define GAME_MAIN_SHARED_H_

#include "types.h"

/* data_02096f64 */
typedef struct HeapInfo {
    u8 pad0[0x2c];
    void *unk2c;
} HeapInfo;                         /* 0x30 bytes */

/* data_02094d80 */
typedef struct Main_02094d80 {
    int unk0;
    int unk4;
    u8 pad8[0xa4];
    u16 unkAC[0x1e];
} Main_02094d80;                    /* 0xe8 bytes */

typedef struct Main_02094e60 {
    u8 pad0[0x14];
    u16 card;
} Main_02094e60;

extern Main_02094e60 data_02094e60;

/* data_02094c60 */
typedef struct Main_02094c60 {
    u8 pad0[0x42];
    u16 unk42;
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

typedef struct Main_020192dc {
    int unk0;
    int unk4;
    u8 pad8[8];
    union {
        unsigned char unk10;
        struct {
            u32 : 24;
            unsigned int unk10_24 : 6;
        };
    };
    u16 unk14;
    u16 unk16;
    unsigned int unk18_0 : 1;
    unsigned int unk18_1 : 1;
    unsigned int unk18_2 : 5;
    unsigned int unk18_7 : 5;
    unsigned int unk18_12 : 20;
} Main_020192dc;                    /* 0x1c bytes */

typedef struct PaletteProxy {
    int unk0[5];
} PaletteProxy;                     /* 0x14 bytes */

typedef struct Main_02019a88 {
    u8 pad0[0x488];
    u32 unk488_0 : 2;
    u32 unk488_2 : 4;
    u32 unk488_6 : 26;
    u8 pad48C[8];
    u32 unk494_0 : 7;
    u32 unk494_7 : 1;
    u32 : 11;
    u32 unk494_19 : 1;
    u32 : 2;
    u32 unk494_22 : 1;
    u32 unk494_23 : 9;
    u8 pad498[0x14];
    int unk4ac;
} Main_02019a88;                    /* 0x4b0 bytes */

/* data_0206c0e0 */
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

/* data_020974a8 */
typedef struct Main_020974a8 {
    u8 pad0[0xf4];
    u16 unkf4;
} Main_020974a8;                    /* 0xf6 bytes */

extern Main_0206c0e0 data_0206c0e0[];
extern Main_02094c60 data_02094c60;
extern HeapInfo data_02096f64;
extern Main_0201c010 data_ov014_0225fca4[];

#endif /* GAME_MAIN_SHARED_H_ */
