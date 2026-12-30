#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Object3dView Object3dView;
typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;
typedef struct {
    void *unk0;
    void *unk4;
    u32 unk8;
    u32 unkc;
} Allocator;

extern char data_0219093c[0xd0];
extern HeapInfo data_02096f64;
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

int func_0202150c(void) {
    Allocator allocator;
    u32 flags;
    volatile u16 *control;

    MI_CpuClear32(data_0219093c, sizeof(data_0219093c));
    Object3d_InitView(0, 0);
    Object3d_InitView(1, 1);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    NNS_G3dInit();
    NNS_FndInitAllocatorForExpHeap(&allocator, data_02096f64.unk2c, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    G3X_Init();
    G3X_InitMtxStack();
    *(volatile u32 *)0x04000540 = 2;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    flags = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((flags | 1) << 8);
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    control = (volatile u16 *)0x04000060;
    *control &= ~0x3002;
    *control &= 0xcffb;
    *control = (*control & ~0x3000) | 8;
    *control = (*control & ~0x3000) | 0x10;
    *control &= 0xcfdf;
    G3X_SetFog(0, 0, 0, 0);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    G3X_SetOneDotDepth(0);
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    GX_DispOn();
    *(volatile u32 *)0x04001000 |= 0x10000;
    return 1;
}
