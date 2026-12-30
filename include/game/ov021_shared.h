/* Records of overlay 21 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV021_SHARED_H_
#define GAME_OV021_SHARED_H_

#include "types.h"
#include "game/library_objects.h"
#include "game/scene2d.h"

typedef struct Ov021_02261ebc {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    CellAnimation *unk10[2];
    void *unk18;
    void *unk1c;
} Ov021_02261ebc;                   /* 0x20 bytes */

/* data_ov021_022622e0 */
typedef struct Ov021SceneState {
    int step;
    int unk4;
    int unk8;
    u8 padC[0x40];
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    u8 pad6C[0x10];
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int widths[2];
    int unk98;
    u16 colours[16];
    u8 padBC[0xd8];
    Ov021_02261ebc unk194[4];
} Ov021SceneState;                  /* 0x214 bytes */

typedef struct Ov021_02262028 {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    void *unk10[2];
    void *unk18;
    void *unk1c;
} Ov021_02262028;                   /* 0x20 bytes */

typedef struct Ov021RenderObj {
    u8 pad0[0x54];
} Ov021RenderObj;                   /* 0x54 bytes */

typedef struct Ov021_0225f894 {
    void *unk0;
    void *unk4;
    void *unk8;
    G3dModel *unkC;
    Ov021RenderObj unk10;
} Ov021_0225f894;                   /* 0x64 bytes */

extern Ov021SceneState data_ov021_022622e0;

#endif /* GAME_OV021_SHARED_H_ */
