#include "game/card_files.h"
#include <nitro/mi.h>
#include "../game/ov004_shared.h"
#include "../game/save.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

extern u32 data_02092594;
extern u32 data_02067044;
extern CardFiles data_ov004_021bcb88;

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042bb8(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForBGExtPltt(int banks);
extern void GX_SetBankForOBJExtPltt(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern void func_02005b44(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027d10(CardFiles *files);
extern void func_02027be8(int language);
extern void func_02026e2c(int unusedLanguage);
extern int func_0201f160(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void func_0200eb44(void);
extern int func_0201008c(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);
extern int func_ov004_021bb094(Ov004_021bb7d0 *self);
extern int func_ov004_021bb9ac(Ov004_021bd310 *self);
extern int func_ov004_021bbb98(Ov004_021bedd4 *self);

int func_ov004_021b94b0(void) {
    MI_CpuFillFast(MAIN_OAM, 0xc0, 0x400);
    MI_CpuFillFast(SUB_OAM, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast(VRAM_LCDC, 0xa4000);
    func_02042bb8();

    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetBankForTex(0xc);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    REG_POWCNT1 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    REG_DISPCNT &= ~0x1f00;
    GX_DispOn();
    REG_DB_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT |= 0x10000;
    data_02092594 = 1;
    data_02067044 = 0;
    func_02005b44(8);

    Text_SetWidthModeForLanguage(gSave.language);
    func_02027d10(&data_ov004_021bcb88);
    func_02027be8(gSave.language);
    func_02026e2c(gSave.language);
    func_0201f160();
    ScriptPlayer_SetOption(0, 1);
    func_0200eb44();
    func_0201008c(0xc, 0x10, 0x18000, 0, 0x3000);
    func_ov004_021bb094(&data_ov004_021bcbd0);
    func_ov004_021bb9ac(&data_ov004_021bcc44);
    func_ov004_021bbb98(&data_ov004_021bcc74);
    return 1;
}
