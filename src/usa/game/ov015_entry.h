/* An entry in overlay 15's list. Members whose use is not known are named by their offset. */
#ifndef GAME_OV015_ENTRY_H_
#define GAME_OV015_ENTRY_H_

#include "game/types.h"
#include <nitro/vec.h>

typedef struct Ov015Entry {
    void (*draw)(struct Ov015Entry *entry, Vec3 *position, int hidden);
    int unk4, unk8;                 /* place: x and y */
    Vec3 unkC;
    u32 unk18_0 : 1;
    u32 unk18_1 : 1;
    u32 unk18_2 : 1, unk18_3 : 8, unk18_11 : 8, : 13;
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 1;
    u32 unk1C_13 : 8;               /* counts up while bit 12 is set */
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u32 unk1C_23 : 8, : 1;
    u8 unk20;                       /* id */
    u8 unk21;                       /* kind */
    u8 unk22, unk23;
} Ov015Entry;                       /* 0x24 bytes */

extern Ov015Entry data_ov015_022822c4[];

typedef struct {
    u32 unk0[7];
} Ov015_0226505c;
extern int func_ov015_0227c070(Ov015_0226505c *self);
extern void func_ov015_0227b808(Ov015Entry *self, u32 value);

#endif /* GAME_OV015_ENTRY_H_ */
