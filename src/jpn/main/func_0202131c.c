#include "../game/scene2d.h"
#include "../game/object3d.h"
#include "../game/script_objects.h"
#include <nitro/mi.h>
#include "../game/main_shared.h"

extern ScriptCamera data_0218ef7c[1];
extern Object3dView *Object3d_InitView(int kind, int index);
extern void NNS_G3dInit(void);
extern void NNS_FndInitAllocatorForExpHeap(void *storage, void *heap, int alignment);
extern void NNS_GfdInitFrmTexVramManager(unsigned int slots, int callbacks);
extern void NNS_GfdInitFrmPlttVramManager(int size, int flag);
extern void G3X_Init(void);
extern void G3X_InitMtxStack(void);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G3X_SetFog(int a, int b, int c, short d);
extern void G3X_SetClearColor(int colour, int alpha, short depth, int polygonId, int fog);
extern void G3X_SetOneDotDepth(int arg);
extern void GX_DispOn(void);

int func_0202131c(void) {
    Allocator allocator;
    u32 flags;
    volatile u16 *control;

    MI_CpuClear32(data_0218ef7c, sizeof(data_0218ef7c));
    Object3d_InitView(0, 0);
    Object3d_InitView(1, 1);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x200010;
    NNS_G3dInit();
    NNS_FndInitAllocatorForExpHeap(&allocator, data_02095644.unk2c, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    G3X_Init();
    G3X_InitMtxStack();
    REG_SWAP_BUFFERS = 2;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    flags = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((flags | 1) << 8);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    control = &REG_DISP3DCNT;
    *control &= ~0x3002;
    *control &= 0xcffb;
    *control = (*control & ~0x3000) | 8;
    *control = (*control & ~0x3000) | 0x10;
    *control &= 0xcfdf;
    G3X_SetFog(0, 0, 0, 0);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    G3X_SetOneDotDepth(0);
    REG_VIEWPORT = 0xbfff0000;
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    return 1;
}
