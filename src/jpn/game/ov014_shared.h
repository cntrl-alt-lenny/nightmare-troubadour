/* Records of overlay 14 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV014_SHARED_H_
#define GAME_OV014_SHARED_H_

#include "game/types.h"
#include "../game/scene2d.h"
#include "../game/ov000_shared.h"

/* data_ov014_02274ec0 */
typedef struct Ov014_022601e0 {
    G3dRenderObj unk0[3];
    G3dModel *unkfc[3];
    Ov000Unk *unk108[6];
    G3dResFile *unk120[8];
    struct AnimationBank *unk140[4];
    CellBank *unk150[4];
    CellAnimation *unk160[9];
    void *unk184[4][2];
    int unk1a4;
    u32 unk1a8_0 : 1;
    u32 unk1a8_1 : 4;
    u32 unk1a8_5 : 1;
    u32 unk1a8_6 : 4;
    u32 unk1a8_10 : 1;
    u32 unk1a8_11 : 4;
    u32 unk1a8_15 : 8;
    u32 unk1a8_23 : 8;
    u32 unk1a8_31 : 1;
    u32 unk1ac : 8;
    u32 unk1ad : 8;
    u32 unk1ac_16 : 1;
    u32 unk1ac_17 : 1;
    u32 unk1ac_18 : 1;
    u32 unk1ac_19 : 1;
    u32 unk1ac_20 : 4;
    int unk1b0;
    u32 unk1b4;
} Ov014_022601e0;                   /* 0x1b8 bytes */

extern Ov014_022601e0 data_ov014_02274ec0;

#endif /* GAME_OV014_SHARED_H_ */
