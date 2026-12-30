/* Records of overlay 18 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV018_SHARED_H_
#define GAME_OV018_SHARED_H_

#include "game/types.h"
#include "../game/main_shared.h"
#include "../game/ov000_core.h"
#include "game/sprite_palette.h"

typedef struct Ov018ImageProxy {
    int unk0[9];
} Ov018ImageProxy;                  /* 0x24 bytes */

/* data_ov018_022750c0 */
typedef struct Ov018_022602c0 {
    Ov018ImageProxy unk0[3];
    SpritePaletteLocation unk6c[2];
    u8 pad94[0x2c];
    CellAnimation *unkc0;
    u8 padc4[4];
    CellAnimation *unkc8, *unkcc, *unkd0;
    u8 padd4[0x58];
    Ov000Button unk12c[5];
    Ov000Menu unk190;
    u8 pad23c[0x80];
    int unk2bc;
    int unk2c0;
    u32 unk2c4_0 : 9;
    u32 unk2c4_9 : 2;
    int unk2c4_11 : 10;
    u32 unk2c4_21 : 4;
    u32 unk2c4_25 : 4;
    u32 unk2c4_29 : 3;
    u32 unk2c8_0 : 8;
    u32 unk2c8_8 : 1;
    u32 unk2c8_9 : 16;
    u32 unk2c8_25 : 7;
    u16 unk2cc;
    int unk2d0, unk2d4, unk2d8;
} Ov018_022602c0;                   /* 0x2dc bytes */

extern Ov018_022602c0 data_ov018_022750c0;

extern CellAnimation *data_ov018_02275180[];

#endif /* GAME_OV018_SHARED_H_ */
