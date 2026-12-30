#include "../game/scene2d.h"
#include "../game/object3d.h"
#include "../game/dma.h"
#include "../game/model_lookup.h"
#include "../game/model_resources.h"

typedef unsigned short u16;
typedef unsigned int u32;

void G3d_ResetDrawingState(void)
{
    while (REG_GXSTAT & 0x08000000) {
    }
    REG_GXSTAT |= 0x8000;
    REG_DISP3DCNT |= 0x2000;
    REG_DISP3DCNT |= 0x1000;
    G3d_ResetMatrixStacks();
    REG_POLYGON_ATTR = 0x1f0080;
    REG_TEXIMAGE_PARAM = 0;
    REG_PLTT_BASE = 0;
}
