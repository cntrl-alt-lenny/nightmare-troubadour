/* Records of overlay 17 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV017_SHARED_H_
#define GAME_OV017_SHARED_H_

#include "types.h"
#include "game/scene2d.h"

typedef struct Ov017ImageProxy {
    int unk0[9];
} Ov017ImageProxy;                  /* 0x24 bytes */

typedef struct Ov017PaletteProxy {
    int unk0[5];
} Ov017PaletteProxy;                /* 0x14 bytes */

typedef struct Ov017_02260770Part12C {
    u32 unk0_0 : 1;
    u32 unk0_1 : 1;
    u32 unk0_2 : 1;
    u32 unk0_3 : 29;
    u8 pad4[0x10];
} Ov017_02260770Part12C;            /* 0x14 bytes */

typedef struct Ov017_02260770Part25C {
    char *unk0;
    u8 unk4;
} Ov017_02260770Part25C;            /* 0x8 bytes */

/* data_ov017_02260770 */
typedef struct Ov017_02260770 {
    Ov017ImageProxy unk0[2];
    Ov017PaletteProxy unk48[2];
    u8 pad70[0xbc];
    union {
        Ov017_02260770Part12C unk12c;
        u32 unk12C;
    };
    u8 pad140[0x11c];
    Ov017_02260770Part25C unk25c[0x28];
    u8 pad39C[4];
    TextState unk3a0;
    u8 pad3D4[4];
    TextState unk3d8;
    TextState unk40c;
    TextState unk440;
    u32 unk474_0 : 1;
    u32 unk474_1 : 16;
    u32 unk474_17 : 15;
    u16 unk478;
    u8 unk47a;
    u8 unk47b;
    u32 unk47c_0 : 8;
    u32 unk47c_8 : 8;
    u32 unk47c_16 : 1;
    u32 unk47c_17 : 15;
    u8 unk480;
} Ov017_02260770;                   /* 0x484 bytes */

#endif /* GAME_OV017_SHARED_H_ */
