#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/ov003_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

typedef struct TextState TextState;

typedef Ov003_021bb3a8 Struct_ov003_021b97a0;

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042b78(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForBGExtPltt(int banks);
extern void GX_SetBankForOBJExtPltt(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern int func_0201f118(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void Text_InitArea(TextState *text, int width, int height);
extern void func_02005b14(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern int func_ov003_021b7554(Struct_ov003_021b97a0 *self);
extern u32 data_02092534;
extern u32 data_02067004;
extern TextState data_020924d0;

int func_ov003_021b6e34(void) {
    MI_CpuFillFast(MAIN_OAM, 0xc0, 0x400);
    MI_CpuFillFast(SUB_OAM, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast(VRAM_LCDC, 0xa4000);
    func_02042b78();
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJExtPltt(0x20);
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
    data_02092534 = 0;
    data_02067004 = 1;
    Text_InitArea(&data_020924d0, 0x20, 0x18);
    func_02005b14(4);
    Text_SetWidthModeForLanguage(gSave.language);
    func_0201f118();
    ScriptPlayer_SetOption(0, 1);
    func_ov003_021b7554(&data_ov003_021b9128);
    return 1;
}
