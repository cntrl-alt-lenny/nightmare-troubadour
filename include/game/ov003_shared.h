/* Records of overlay 3 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV003_SHARED_H_
#define GAME_OV003_SHARED_H_

#include "types.h"
#include "game/script_player.h"

/* data_ov003_021bb224 */
typedef struct Ov003_021bb224 {
    void *unk0;
    void *unk4;
    int unk8;
    union {
        char unkC[0x58];
        struct {
            u8 padC_1[0x50];
            int unk5C;
            int unk60;
        };
    };
    int unk64;
    int unk68;
    u8 pad6C[4];
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    u8 pad94[0x40];
    int unkD4;
    int unkd8;
    u8 padDC[4];
} Ov003_021bb224;                   /* 0xe0 bytes */

/* data_ov003_021bb3a8 */
typedef struct Ov003_021bb3a8 {
    Script *script;
    int state;
    int timer;
} Ov003_021bb3a8;                   /* 0xc bytes */

typedef struct Ov003_021b7460 {
    u8 pad0[0x64];
    int unk64;
    u8 pad68[4];
    int unk6C;
    u8 pad70[0x14];
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    u8 pad94[0x40];
    int unkd4;
} Ov003_021b7460;                   /* 0xd8 bytes */

typedef struct Ov003_021b6be8PartC {
    char unk0[0x20];
    int unk20;
    int unk24;
} Ov003_021b6be8PartC;              /* 0x28 bytes */

typedef struct Ov003_021b6be8 {
    Script *unk0;
    int unk4;
    int unk8;
    Ov003_021b6be8PartC unkC[0x46];
    int unkAFC;
    int unkB00;
    int unkB04;
} Ov003_021b6be8;                   /* 0xb08 bytes */

typedef struct Ov003_021b8e4c {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
} Ov003_021b8e4c;                   /* 0x1c bytes */

typedef struct Ov003ScrollBarPart14 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Ov003ScrollBarPart14;             /* 0x8 bytes */

/* data_ov003_021bb310 */
typedef struct Ov003ScrollBar {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    Ov003ScrollBarPart14 unk14[5];
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
} Ov003ScrollBar;                   /* 0x5c bytes */

extern Ov003_021bb224 data_ov003_021bb224;
extern Ov003ScrollBar data_ov003_021bb310;
extern Ov003_021b8e4c data_ov003_021bb378;
extern Ov003_021bb3a8 data_ov003_021bb3a8;

#endif /* GAME_OV003_SHARED_H_ */
