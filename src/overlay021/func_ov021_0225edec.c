#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    char pad0[0xfc];
    u32 unkFC;
} State;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
} Struct_02094160;

typedef struct CardData CardData;
typedef struct Allocator Allocator;

extern HeapInfo data_02096f64;
extern Allocator data_ov021_0226239c;
extern int gG3dGlobal_ProjectionMatrix[];
extern State gG3dGlobal;
extern Struct_02096fa8 data_02096fa8;
extern CardData data_ov021_022622f0;
extern Struct_02094160 gSharedState;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForOBJExtPltt(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void G3X_SetClearColor(int colour, int alpha, short depth, int polygonId, int fog);
extern void NNS_FndInitAllocatorForExpHeap(void *storage, void *heap, int alignment);
extern void NNS_GfdInitFrmTexVramManager(unsigned int slots, int callbacks);
extern void NNS_GfdInitFrmPlttVramManager(int size, int flag);
extern void OS_InitTick(void);
extern void NNS_G3dGlbInit(void);
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale, int load, int *out);
extern void NNS_G3dGlbMaterialColorDiffAmb(int diffuse, int ambient, int isVertexColour);
extern void NNS_G3dGlbMaterialColorSpecEmi(int specular, int emission, int useShininessTable);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void GX_DispOn(void);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027eb8(CardData *files);
extern void func_02026fd4(int unusedLanguage);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_02006308(int engines);
extern void func_ov021_02261adc(void);
extern void func_ov021_022619a4(int side);
extern void func_ov021_022616d8(void);
extern void func_ov021_02261174(void);
extern void func_ov021_022605d8(void);
extern void func_ov021_02261d48(void);
extern void Runtime_SetRandomSeed(u32 seed);

int func_ov021_0225edec(void) {
    volatile u32 *mainDisplay = (volatile u32 *)0x04000000;
    volatile u32 *subDisplay = (volatile u32 *)0x04001000;
    volatile u16 *disp3d = (volatile u16 *)0x04000060;
    u32 planes;

    *(volatile u16 *)0x04000304 |= 0x8000;
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    MI_CpuFillFast((void *)0x07000000, 0xc0, 0x400);
    MI_CpuFillFast((void *)0x07000400, 0xc0, 0x400);
    MI_CpuClearFast((void *)0x05000000, 0x400);
    MI_CpuClearFast((void *)0x05000400, 0x400);
    *mainDisplay &= ~0x1f00;
    *subDisplay &= ~0x1f00;
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x06800000, 0xa4000);
    func_02043820();
    GX_SetBankForBG(0x10);
    GX_SetBankForOBJ(2);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetBankForTex(1);
    GX_SetBankForTexPltt(0x40);
    GX_SetGraphicsMode(1, 0, 1);

    *disp3d &= ~0x3002;
    *disp3d = (*disp3d & ~0x3000) | 0x10;
    *disp3d &= 0xcffb;
    *disp3d = (*disp3d & ~0x3000) | 8;
    *(volatile u32 *)0x04000540 = 2;
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);

    NNS_FndInitAllocatorForExpHeap(&data_ov021_0226239c, data_02096f64.unk2c, 4);
    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);
    OS_InitTick();
    NNS_G3dGlbInit();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 0, gG3dGlobal_ProjectionMatrix);
    gG3dGlobal.unkFC &= ~0x50;
    NNS_G3dGlbMaterialColorDiffAmb(0x7fff, 0x7fff, 1);
    NNS_G3dGlbMaterialColorSpecEmi(0x4210, 0, 0);
    NNS_G3dGlbLightVector(0, -0x93d, -0x93d, -0x93d);
    NNS_G3dGlbLightVector(1, 0x93d, -0x93d, -0x93d);
    NNS_G3dGlbLightVector(2, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(3, 0, 0, -0x1000);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x2108);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();

    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    planes = (*mainDisplay & 0x1f00) >> 8;
    *mainDisplay = (*mainDisplay & ~0x1f00) | ((planes | 1) << 8);
    GX_DispOn();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    *subDisplay |= 0x10000;
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    func_02027eb8(&data_ov021_022622f0);
    func_02026fd4(data_02096fa8.unk4_0);
    *mainDisplay = (*mainDisplay & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    *subDisplay = (*subDisplay & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    func_0201c2f8();
    func_02006308(1);
    func_02006308(2);
    func_ov021_02261adc();
    func_ov021_022619a4(0);
    func_ov021_022619a4(1);
    func_ov021_022616d8();
    func_ov021_02261174();
    func_ov021_022605d8();
    func_ov021_02261d48();
    planes = (*subDisplay & 0x1f00) >> 8;
    *subDisplay = (*subDisplay & ~0x1f00) | ((planes | 0x12) << 8);
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 2, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x12, -16);
    Runtime_SetRandomSeed(gSharedState.unk2c);
    return 1;
}
