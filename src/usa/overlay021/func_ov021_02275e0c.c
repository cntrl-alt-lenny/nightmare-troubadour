#include "game/card_files.h"
#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/display_load.h"
#include "../game/model_globals.h"
#include "../game/shared_scene.h"
#include "../game/model_projection.h"
#include "../game/main_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

extern Allocator data_ov021_0227939c;
extern CardFiles data_ov021_022792f0;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042bb8(void);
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
extern void func_02027d10(CardFiles *files);
extern void func_02026e2c(int unusedLanguage);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c150(void);
extern void func_02006230(int engines);
extern void func_ov021_02278af8(void);
extern void func_ov021_022789c4(int side);
extern void func_ov021_022786f8(void);
extern void func_ov021_02278194(void);
extern void func_ov021_022775f8(void);
extern void func_ov021_02278d64(void);
extern void Runtime_SetRandomSeed(u32 seed);

int func_ov021_02275e0c(void) {
    volatile u32 *mainDisplay = &REG_DISPCNT;
    volatile u32 *subDisplay = &REG_DB_DISPCNT;
    volatile u16 *disp3d = &REG_DISP3DCNT;
    u32 planes;

    REG_POWCNT1 |= 0x8000;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    MI_CpuFillFast(MAIN_OAM, 0xc0, 0x400);
    MI_CpuFillFast(SUB_OAM, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    *mainDisplay &= ~0x1f00;
    *subDisplay &= ~0x1f00;
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast(VRAM_LCDC, 0xa4000);
    func_02042bb8();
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
    REG_SWAP_BUFFERS = 2;
    REG_VIEWPORT = 0xbfff0000;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);

    NNS_FndInitAllocatorForExpHeap(&data_ov021_0227939c, data_020956a4.unk2c, 4);
    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);
    OS_InitTick();
    NNS_G3dGlbInit();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 0, (int *)&gG3dGlobal_ProjectionMatrix);
    gG3dGlobal.flags &= ~0x50;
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

    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    planes = (*mainDisplay & 0x1f00) >> 8;
    *mainDisplay = (*mainDisplay & ~0x1f00) | ((planes | 1) << 8);
    GX_DispOn();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    *subDisplay |= 0x10000;
    Text_SetWidthModeForLanguage(gSave.language);
    func_02027d10(&data_ov021_022792f0);
    func_02026e2c(gSave.language);
    *mainDisplay = (*mainDisplay & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    *subDisplay = (*subDisplay & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    func_0201c150();
    func_02006230(1);
    func_02006230(2);
    func_ov021_02278af8();
    func_ov021_022789c4(0);
    func_ov021_022789c4(1);
    func_ov021_022786f8();
    func_ov021_02278194();
    func_ov021_022775f8();
    func_ov021_02278d64();
    planes = (*subDisplay & 0x1f00) >> 8;
    *subDisplay = (*subDisplay & ~0x1f00) | ((planes | 0x12) << 8);
    G2x_SetPlaneBrightness(&REG_BLDCNT, 2, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x12, -16);
    Runtime_SetRandomSeed(gSharedState.frame);
    return 1;
}
