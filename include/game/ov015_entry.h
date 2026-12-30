/* The 34 entries of overlay 15's list. Members whose use is not known are named by their offset. */
#ifndef GAME_OV015_ENTRY_H_
#define GAME_OV015_ENTRY_H_

#include "types.h"

typedef struct {
    int unk0;
    int unk4, unk8;                 /* place: x and y */
    u8 padC[0xc];
    u32 unk18_0 : 1;
    u32 unk18_1 : 1;
    u32 : 30;
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 1;
    u32 unk1C_13 : 8;               /* counts up while bit 12 is set */
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u32 : 9;
    u8 unk20;                       /* id */
    u8 unk21;                       /* kind */
    u8 pad22[2];
} Ov015Entry;                       /* 0x24 bytes */

extern Ov015Entry data_ov015_0226b424[];

#endif /* GAME_OV015_ENTRY_H_ */
