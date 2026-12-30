#include "game/object3d.h"
#include "game/scene2d.h"
#include "game/memory_clear.h"
#include "game/ov020_oam.h"
#include "game/save.h"

#ifndef REG_SWAP_BUFFERS
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#endif

typedef struct CardData CardData;

extern OamManager data_ov020_02282b14;
extern CardData data_ov020_02282ad8;

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GX_DispOn(void);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_02035eec(void);
extern int func_02035d44(OamManager *manager, u16 first, u16 count, u16 firstMatrix, u16 matrixCount, int engine);
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027eb8(CardData *files);
extern void func_02027d90(int language);
extern int func_0201f308(void);
extern void func_0200ecf8(void);
extern int func_02010240(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);

int func_ov020_02256b54(void) {
    REG_POWCNT1 |= 0x8000;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    MI_CpuFillFast((void *)0x07000000, 0xc0, 0x400);
    MI_CpuFillFast((void *)0x07000400, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x06800000, 0xa4000);
    func_02043820();
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetGraphicsMode(1, 0, 1);
    REG_SWAP_BUFFERS = 2;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x100;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    GX_DispOn();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1000;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    REG_DB_DISPCNT |= 0x10000;
    func_02035eec();
    func_02035d44(&data_ov020_02282b14, 0, 0x80, 0, 0x20, 0);
    func_02035d44(&gOv020_BoardOamManager, 0, 0x80, 0, 0x20, 1);
    func_02005c1c(4);
    Text_SetWidthModeForLanguage(gSave.language);
    func_02027eb8(&data_ov020_02282ad8);
    func_02027d90(gSave.language);
    func_0201f308();
    func_0200ecf8();
    func_02010240(3, 0x10, 0x18000, 0, 0x3000);
    return 1;
}
