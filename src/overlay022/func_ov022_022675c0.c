#include "game/ov022_shared.h"

typedef struct {
    char pad0[0xfc];
    u32 unkFC;
} State;

typedef G3dRenderObj Ov000Obj;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

extern Allocator data_ov022_0226aa1c;
extern int gG3dGlobal_ProjectionMatrix[];
extern State gG3dGlobal;
extern Ov022_0225f13c data_ov022_0226aa90;
extern const char data_ov022_02267e1c[];
extern void *data_ov022_0226aa9c;
extern Ov000Obj data_ov022_0226aaa0;

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern int Vram_ResetBgExtPaletteBanks(void);
extern int Vram_ResetTextureBanks(void);
extern int Vram_ResetTexturePaletteBanks(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForBGExtPltt(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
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
extern void *func_ov000_021b8ff8(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(G3dRenderObj *object, G3dModel *model);
extern void G3d_SetAllCullModes(G3dModel *model, int cull);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);
extern int func_02020998(void);
extern void GX_DispOn(void);
extern void func_0202905c(int arg0, int arg1);
extern void func_02028d60(int visible);

void func_ov022_022675c0(void) {
    G3dResFile **file;
    char *set;
    G3dModel **model;
    u32 planes;

    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    Vram_ResetBgExtPaletteBanks();
    Vram_ResetTextureBanks();
    Vram_ResetTexturePaletteBanks();
    GX_SetBankForBG(0x10);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x20);

    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = 2;
    REG_VIEWPORT = 0xbfff0000;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);

    NNS_FndInitAllocatorForExpHeap(&data_ov022_0226aa1c, data_02096f64.unk2c, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);
    OS_InitTick();
    NNS_G3dGlbInit();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 0, gG3dGlobal_ProjectionMatrix);
    gG3dGlobal.unkFC &= ~0x50;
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
    file = (G3dResFile **)&data_ov022_0226aa90.unk0;
    *file = func_ov000_021b8ff8(data_ov022_02267e1c);
    set = NNS_G3dGetMdlSet(*file);
    model = (G3dModel **)&data_ov022_0226aa9c;
    *model = (G3dModel *)(set + *(u32 *)(set + *(u16 *)(set + 0xe) + 0xc));
    func_020373f4(&data_ov022_0226aaa0, *model);
    G3d_SetAllCullModes(*model, 3);
    G3d_SetAllLightMasks(*model, 3);
    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 1) << 8);
    func_02020998();

    REG_BG1CNT &= ~3;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x208;
    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x408;
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    func_0202905c(1, 2);
    func_02028d60(1);
}
