/* Records of overlay 14 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV014_SHARED_H_
#define GAME_OV014_SHARED_H_

#include "types.h"
#include "game/scene2d.h"

/* data_ov014_022601e0 */
typedef struct Ov014_022601e0 {
    u8 pad0[0x160];
    CellAnimation *unk160[4];
    u8 pad170[0x38];
    u32 unk1a8_0 : 1;
    u32 unk1a8_1 : 4;
    u8 pad1AC[1];
    u8 unk1ad;
} Ov014_022601e0;                   /* 0x1b0 bytes */

extern Ov014_022601e0 data_ov014_022601e0;

#endif /* GAME_OV014_SHARED_H_ */
