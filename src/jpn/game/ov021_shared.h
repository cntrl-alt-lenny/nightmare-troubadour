/* Records of overlay 21 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV021_SHARED_H_
#define GAME_OV021_SHARED_H_

#include "game/types.h"
#include "../game/library_objects.h"
#include "../game/scene2d.h"

typedef struct Ov021_0225f894 {
    void *unk0;
    void *unk4;
    void *unk8;
    G3dModel *unkC;
    G3dRenderObj unk10;
} Ov021_0225f894;                   /* 0x64 bytes */

typedef struct Ov021_02262028 {
    int unk0;
    int unk4;
    struct AnimationBank *unk8;
    CellBank *unkc;
    CellAnimation *unk10[2];
    void *unk18;
    void *unk1c;
} Ov021_02262028;                   /* 0x20 bytes */

/* data_ov021_02277100 */
typedef struct Ov021SceneState {
    int step;
    int unk4;
    int unk8;
    u8 padC[0x40];
    int unk4c[2];
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c[2];
    int unk74[2];
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int widths[2];
    int unk98;
    u16 colours[16];
    u8 padBC[0x10];
    Ov021_0225f894 unkcc[2];
    Ov021_02262028 unk194[4];
} Ov021SceneState;                  /* 0x214 bytes */

extern Ov021SceneState data_ov021_02277100;
extern void func_ov021_02276cf8(Ov021_02262028 *arg0, int engine, int x, int y, int arg4, int arg5);
extern void func_ov021_02276e64(Ov021_02262028 *arg0);
extern void func_ov021_022746d4(Ov021_0225f894 *arg0);

#endif /* GAME_OV021_SHARED_H_ */
