/* Records of overlay 18 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV018_SHARED_H_
#define GAME_OV018_SHARED_H_

#include "types.h"

typedef struct Ov018ImageProxy {
    int unk0[9];
} Ov018ImageProxy;                  /* 0x24 bytes */

typedef struct Ov018PaletteProxy {
    int unk0[5];
} Ov018PaletteProxy;                /* 0x14 bytes */

typedef struct Ov018Item {
    u32 unk0;
    u8 pad4[0x10];
} Ov018Item;                        /* 0x14 bytes */

/* data_ov018_022602c0 */
typedef struct Ov018_022602c0 {
    Ov018ImageProxy unk0[3];
    Ov018PaletteProxy unk6c[2];
    u8 pad94[0x98];
    Ov018Item unk12c[4];
    u8 pad17C[0x140];
    int unk2bc;
    int unk2c0;
    u32 unk2c4_0 : 9;
    u32 unk2c4_9 : 2;
    int unk2c4_11 : 10;
    u32 unk2c4_21 : 4;
    u32 unk2c4_25 : 7;
    u32 unk2c8_0 : 8;
    u32 unk2c8_8 : 1;
    u32 unk2c8_9 : 16;
    u32 unk2c8_25 : 7;
    u16 unk2cc;
} Ov018_022602c0;                   /* 0x2d0 bytes */

#endif /* GAME_OV018_SHARED_H_ */
