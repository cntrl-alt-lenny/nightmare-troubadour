#include "../game/display_load.h"
#include "../game/object3d.h"
#include "../game/ov000_core.h"

typedef int BOOL;
typedef unsigned int u32;

extern int func_02027d00(void);
extern void G3d_ResetDrawingState(void);

void func_ov022_0227c090(int width) {
    if (!func_02027d00()) {
        return;
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    REG_MTX_PUSH = 0;
    REG_MTX_TRANS = 0x33000;
    REG_MTX_TRANS = 0x60000;
    REG_MTX_TRANS = 0x1000;
    REG_MTX_SCALE = width << 7;
    REG_MTX_SCALE = 0x80000;
    REG_MTX_SCALE = 0x1000;
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 2;
    REG_DIF_AMB = 0x4210ffff;
    REG_SPE_EMI = 0x4210;
    REG_TEXIMAGE_PARAM = 0x56402000;
    REG_PLTT_BASE = 0x100;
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
