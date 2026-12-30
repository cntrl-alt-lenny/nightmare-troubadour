#include <nitro/mi.h>
#include "../game/ov009_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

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
extern int func_ov009_021b46e0(Ov009_021b6954 *arg0);
extern u32 data_02092534;
extern u32 data_02067004;

int func_ov009_021b430c(void) {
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
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForBGExtPltt(0x20);
    GX_SetBankForOBJExtPltt(0x40);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    REG_POWCNT1 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    REG_DISPCNT &= ~0x1f00;
    GX_DispOn();
    REG_DB_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT |= 0x10000;
    data_02092534 = 0;
    data_02067004 = 1;
    func_0201f118();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetOption(1, 1);
    func_ov009_021b46e0(&data_ov009_021b47b4);
    return 1;
}
