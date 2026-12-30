/* region_sync: this region's own header
 * Only the sprite group at 0x50 remains. The model starts at
 * 0xf8 and keeps its EUR member name unk190. */
/* Records of overlay 19 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV019_SHARED_H_
#define GAME_OV019_SHARED_H_

#include "game/types.h"
#include "library_objects.h"
#include "ov000_shared.h"
#include "scene2d.h"

typedef struct Ov019_0225fb00 {
    void *unk0;
    G3dResFile *unk4[2];
    Ov000Unk *unkC[3];
    G3dModel *unk18;
    G3dRenderObj unk1c;
} Ov019_0225fb00;                   /* 0x70 bytes */

typedef struct Ov019_0225fd68 {
    int unk0;
    int unk4;
    struct AnimationBank *unk8;
    CellBank *unkc;
    CellAnimation *unk10[32];
    void *unk90;
    void *unk94;
} Ov019_0225fd68;                   /* 0x98 bytes */

extern void func_ov019_02276b38(Ov019_0225fd68 *arg0, int engine, int x, int y, int arg4, int arg5);
extern void func_ov019_02276bac(Ov019_0225fd68 *arg0, int engine, int x, int y, int arg4, int frame);
extern void func_ov019_02276ab4(Ov019_0225fb00 *arg0);
extern void func_ov019_02276d1c(Ov019_0225fd68 *arg0);

typedef struct {
    char pad0[0x3c];
    int unk3C, unk40, unk44, unk48, unk4C;
    Ov019_0225fd68 unk50;
    char padE8[0x10];
    Ov019_0225fb00 unk190;
} Ov019_0225ff24;

extern Ov019_0225ff24 data_ov019_02276ea4;

extern void func_ov019_022768a0(Ov019_0225fb00 *arg0, int unused2, int unused3, int unused4);

#endif /* GAME_OV019_SHARED_H_ */
