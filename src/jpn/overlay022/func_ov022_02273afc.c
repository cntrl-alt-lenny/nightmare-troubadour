#include "../game/model_globals.h"
#include "../game/model_projection.h"
#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "../game/display_load.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

extern const char data_ov022_0227c860[];
extern const char data_ov022_0227c870[];

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern int Vram_ResetBgExtPaletteBanks(void);
extern int Vram_ResetTextureBanks(void);
extern int Vram_ResetTexturePaletteBanks(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForBGExtPltt(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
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
extern void func_ov022_0227402c(Ov022_0225f320 *arg0, const char *name);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void GX_DispOn(void);
extern void *func_0202d1bc(int a, int b, int c, int d);

void func_ov022_02273afc(void) {
    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    Vram_ResetBgExtPaletteBanks();
    Vram_ResetTextureBanks();
    Vram_ResetTexturePaletteBanks();
    GX_SetBankForBG(2);
    GX_SetBankForOBJ(0x10);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForTex(1);
    GX_SetBankForTexPltt(0x20);

    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = 2;
    REG_VIEWPORT = 0xbfff0000;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);

    NNS_FndInitAllocatorForExpHeap(&data_ov022_0227f75c, data_02095644.unk2c, 4);
    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);
    OS_InitTick();
    NNS_G3dGlbInit();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 0, (int *)&gG3dGlobal_ProjectionMatrix);
    gG3dGlobal.flags &= ~0x50;
    NNS_G3dGlbMaterialColorDiffAmb(0x7fff, 0x7fff, 1);
    NNS_G3dGlbMaterialColorSpecEmi(0x4210, 0, 0);
    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightVector(1, 0x93d, -0x93d, -0x93d);
    NNS_G3dGlbLightColor(1, 0x318c);
    NNS_G3dGlbLightVector(2, -0x93d, -0x93d, -0x93d);
    NNS_G3dGlbLightColor(2, 0x318c);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();

    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    func_ov022_0227402c(&data_ov022_0227f76c, data_ov022_0227c860);
    {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 1) << 8);
    }
    REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    func_ov022_02274288(&data_ov022_0227f62c, data_ov022_0227c870, 1, 0x400, 0);
    {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0x10) << 8);
    }
    GX_DispOn();

    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = 2;
    func_0202d1bc(2, 1, 0, -1);
}
