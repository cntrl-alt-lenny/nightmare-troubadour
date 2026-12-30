#include "game/ov001_shared.h"

typedef short s16;
typedef volatile unsigned int vu32;

typedef struct {
    int unk0;
    u32 unk4;
    u32 unk8;
} UnkTexture;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} UnkRange;

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkSize;

#define REG_MTX_MODE       (*(vu32 *)0x04000440)
#define REG_MTX_PUSH       (*(vu32 *)0x04000444)
#define REG_MTX_POP        (*(vu32 *)0x04000448)
#define REG_MTX_IDENTITY   (*(vu32 *)0x04000454)
#define REG_MTX_SCALE      (*(vu32 *)0x0400046c)
#define REG_MTX_TRANS      (*(vu32 *)0x04000470)
#define REG_TEXCOORD       (*(vu32 *)0x04000488)
#define REG_VTX_16         (*(vu32 *)0x0400048c)
#define REG_POLYGON_ATTR   (*(vu32 *)0x040004a4)
#define REG_TEXIMAGE_PARAM (*(vu32 *)0x040004a8)
#define REG_PLTT_BASE      (*(vu32 *)0x040004ac)
#define REG_DIF_AMB        (*(vu32 *)0x040004c0)
#define REG_SPE_EMI        (*(vu32 *)0x040004c4)
#define REG_BEGIN_VTXS     (*(vu32 *)0x04000500)
#define REG_END_VTXS       (*(vu32 *)0x04000504)

#define TEXCOORD(s, t) ((u16)(s16)((s) << 4) | ((u16)(s16)((t) << 4) << 16))

extern void G3d_ResetDrawingState(void);
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale, int load, int *out);

void func_ov001_02261428(void *record, int x, int y, Ov001_02261428 *range, UnkSize *size) {
    UnkTexture *texture = record;
    int texSize;
    int width = range->unk4 - range->unk0;
    int height = range->unk6 - range->unk2;
    u32 texAddr = (texture->unk4 & 0xffff) << 3;
    u32 plttAddr = (texture->unk8 & 0xffff) << 3;
    int scaleX;
    int scaleY;
    u32 param;

    if (size != 0) {
        width = size->unk0;
        height = size->unk2;
    }
    switch (texture->unk0) {
    case 0x80:
        texSize = 4;
        break;
    case 0x100:
        texSize = 5;
        break;
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);

    scaleX = width << 12;
    scaleY = height << 12;
    param = (texAddr >> 3) | 0x50000000 | (texSize << 20) | (texSize << 23);
    REG_MTX_PUSH = 0;
    REG_MTX_TRANS = (x << 12) + scaleX / 2;
    REG_MTX_TRANS = (y << 12) + scaleY / 2;
    REG_MTX_TRANS = 0x1000;
    REG_MTX_SCALE = scaleX;
    REG_MTX_SCALE = scaleY;
    REG_MTX_SCALE = 0x1000;
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 2;
    REG_DIF_AMB = 0x4210ffff;
    REG_SPE_EMI = 0x4210;
    REG_TEXIMAGE_PARAM = param | 0x20000000;
    REG_PLTT_BASE = plttAddr >> 4;
    REG_POLYGON_ATTR = 0x1f00c0;
    REG_BEGIN_VTXS = 1;
    REG_TEXCOORD = TEXCOORD(range->unk0, range->unk2);
    REG_VTX_16 = 0xf800f800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = TEXCOORD(range->unk4, range->unk2);
    REG_VTX_16 = 0xf8000800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = TEXCOORD(range->unk4, range->unk6);
    REG_VTX_16 = 0x8000800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = TEXCOORD(range->unk0, range->unk6);
    REG_VTX_16 = 0x800f800;
    REG_VTX_16 = 0;
    REG_END_VTXS = 0;
    REG_MTX_POP = 1;
}
