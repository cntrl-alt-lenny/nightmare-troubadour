/* The work area of the map, overlay 11. Members whose use is not known are named by their offset. */
#ifndef GAME_OV011_WORK_H_
#define GAME_OV011_WORK_H_

#include "ov000_object.h"

typedef struct {
    Ov000Object unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    u32 unk370_9 : 8;
    u32 unk370_17 : 4;
    u32 unk370_21 : 4;
    int unk374, unk378, unk37c, unk380;     /* x, y, width and height, as 0225f994 gives them */
} Ov011ObjectGroup;                 /* 0x384 bytes */

typedef struct {
    Ov000Texture *unk0[2];
    Ov000Object unk8;
    Ov000Object unke4;
    char pad1c0[0x7f4];
    Ov000Texture *unk9b4;
    Ov011ObjectGroup unk9b8;        /* has a label of its own, data_ov011_0226cc9c */
    int unkd3c;
    int unkd40;                     /* 0, 1 or 2 */
    union {
        struct {
            int unkd44_0 : 8;
            int unkd44_8 : 4;
        };
        u8 unkd44;                  /* 0225e500 works on the byte: a step */
    };
} Ov011Work;                        /* 0xd48 bytes */

extern Ov011Work data_ov011_0226c2e4;
extern void func_ov011_0225f818(Ov011ObjectGroup *work);
extern void func_ov011_0225fba4(Ov011ObjectGroup *work);

#endif /* GAME_OV011_WORK_H_ */
