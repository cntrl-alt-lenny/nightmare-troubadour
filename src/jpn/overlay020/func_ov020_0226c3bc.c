#include "../game/display_load.h"
#include "../game/object3d.h"

#ifndef REG_MTX_PUSH
#define REG_MTX_PUSH (*(volatile u32 *)0x04000444)
#define REG_MTX_TRANS (*(volatile u32 *)0x04000470)
#define REG_MTX_SCALE (*(volatile u32 *)0x0400046c)
#define REG_DIF_AMB (*(volatile u32 *)0x040004c0)
#define REG_SPE_EMI (*(volatile u32 *)0x040004c4)
#define REG_TEXIMAGE_PARAM (*(volatile u32 *)0x040004a8)
#define REG_PLTT_BASE (*(volatile u32 *)0x040004ac)
#define REG_POLYGON_ATTR (*(volatile u32 *)0x040004a4)
#define REG_BEGIN_VTXS (*(volatile u32 *)0x04000500)
#define REG_TEXCOORD (*(volatile u32 *)0x04000488)
#define REG_VTX_16 (*(volatile u32 *)0x0400048c)
#define REG_END_VTXS (*(volatile u32 *)0x04000504)
#define REG_MTX_POP (*(volatile u32 *)0x04000448)
#endif

typedef int BOOL;
typedef unsigned int u32;

extern int func_02027d00(void);
extern void G3d_ResetDrawingState(void);

struct Ov020CardText;

void func_ov020_0226c3bc(struct Ov020CardText *unusedView) {
    if (!func_02027d00()) {
        return;
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    REG_MTX_PUSH = 0;
    REG_MTX_TRANS = 0x32000;
    REG_MTX_TRANS = 0x60000;
    REG_MTX_TRANS = 0x1000;
    REG_MTX_SCALE = 0x80000;
    REG_MTX_SCALE = 0x80000;
    REG_MTX_SCALE = 0x1000;
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 2;
    REG_DIF_AMB = 0x4210ffff;
    REG_SPE_EMI = 0x4210;
    REG_TEXIMAGE_PARAM = 0x56402e00;
    REG_PLTT_BASE = 0;
    REG_POLYGON_ATTR = 0x001f00c0;
    REG_BEGIN_VTXS = 1;
    REG_TEXCOORD = 0;
    REG_VTX_16 = 0xf800f800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = 0x800;
    REG_VTX_16 = 0xf8000800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = 0x08000800;
    REG_VTX_16 = 0x08000800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = 0x08000000;
    REG_VTX_16 = 0x0800f800;
    REG_VTX_16 = 0;
    REG_END_VTXS = 0;
    REG_MTX_POP = 1;
}
