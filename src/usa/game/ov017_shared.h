/* Records of overlay 17 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV017_SHARED_H_
#define GAME_OV017_SHARED_H_

#include "game/types.h"
#include "../game/main_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"
#include "../game/ov000_curve.h"
#include "game/sprite_palette.h"

typedef struct Ov017ImageProxy {
    int unk0[9];
} Ov017ImageProxy;                  /* 0x24 bytes */

typedef struct Ov017_02260770Part25C {
    char *unk0;
    u32 unk4 : 8;
    u32 unk4_8 : 1;
    u32 unk4_9 : 23;
} Ov017_02260770Part25C;            /* 0x8 bytes */

/* data_ov017_022774b0 */
typedef struct Ov017_02260770 {
    Ov017ImageProxy unk0[2];
    SpritePaletteLocation unk48[2];
    struct AnimationBank *unk70[2];
    CellBank *unk78[2];
    CellAnimation *unk80[5], *unk94[5];
    struct AnimationBank *unka8[2];
    CellBank *unkb0[2];
    union {
        struct {
            CellAnimation *unkb8[10], *unke0[10];
            void *unk108[2];
        };
        struct {
            u8 padB8[4];
            CellAnimation *unkbc[2][10];
        };
    };
    void *unk110[2];
    Ov000Button unk118[5];
    CellAnimation *unk17c[6];
    u8 pad194[0x78];
    Ov000Curve unk20c;
    u8 pad220[0x3c];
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
    u32 unk47c_17 : 8;
    u32 unk47c_25 : 7;
    u8 unk480;
} Ov017_02260770;                   /* 0x484 bytes */

extern Ov017_02260770 data_ov017_022774b0;

#endif /* GAME_OV017_SHARED_H_ */
