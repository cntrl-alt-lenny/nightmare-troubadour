#include "game/card_files.h"
#include "game/main_shared.h"
#include <nitro/mi.h>
#include "game/save.h"
#include "game/ov005_shared.h"
#include "game/ov000_core.h"
#include "game/scene2d.h"

typedef struct {
    void *unk0;
} UnkStruct;

extern u32 data_02093e54;
extern u32 data_02067c84;
extern CardFiles data_ov005_021c0828;
extern UnkStruct_021ab294 data_ov005_021c0864;

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027eb8(CardFiles *files);
extern void func_02027d90(int language);
extern void func_02026fd4(int unusedLanguage);
extern void func_02026c5c(UnkStruct_021ab294 *arg0);
extern void func_02026b9c(int index);
extern int func_0201f308(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void func_0200ecf8(void);
extern int func_02010240(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);
extern int func_ov005_021bdf34(void *self);
extern int func_ov005_021bf198(Ov005_021c0a94 *self);
extern int func_ov005_021c0100(Ov005_021c0ef4 *self);

int func_ov005_021bb504(void) {
    MI_CpuFillFast(MAIN_OAM, 0xc0, 0x400);
    MI_CpuFillFast(SUB_OAM, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast(VRAM_LCDC, 0xa4000);
    func_02043820();
    GX_SetBankForBG(0x60);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    REG_POWCNT1 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    REG_DISPCNT &= ~0x1f00;
    GX_DispOn();
    REG_DB_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT |= 0x10000;
    data_02093e54 = 1;
    data_02067c84 = 0;
    func_02005c1c(4);
    Text_SetWidthModeForLanguage(gSave.language);
    func_02027eb8(&data_ov005_021c0828);
    func_02027d90(gSave.language);
    func_02026fd4(gSave.language);
    func_02026c5c(&data_ov005_021c0864);
    func_02026b9c(gSave.language);
    func_0201f308();
    ScriptPlayer_SetOption(0, 1);
    func_0200ecf8();
    func_02010240(3, 0x10, 0x18000, 0, 0x3000);
    func_ov005_021bdf34(&data_ov005_021c087c);
    func_ov005_021bf198(&data_ov005_021c0a94);
    func_ov005_021bf850(&data_ov005_021c0b60);
    func_ov005_021c0100(&data_ov005_021c0ef4);
    return 1;
}
