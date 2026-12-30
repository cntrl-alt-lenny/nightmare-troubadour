#include "game/card_files.h"
#include <nitro/mi.h>
#include "../game/ov006_shared.h"
#include "../game/save.h"
#include "../game/shared_scene.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

extern u32 data_02092534;
extern u32 data_02067004;
extern CardFiles data_ov006_021be1a8;
extern const char data_ov006_021bce30[];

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
extern void func_02005b14(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027cc8(CardFiles *files);
extern void func_02027ba0(int language);
extern void func_02026de4(int unusedLanguage);
extern void func_02026c90(const char *name);
extern int func_0201f118(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern int func_ov006_021bc3b8(Ov006_021bb7dc *self);
extern int func_ov006_021bcd04(Ov006_021c03f4 *self);

int func_ov006_021b9268(void) {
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
    func_02005b14(4);
    Text_SetWidthModeForLanguage(gSave.language);
    func_02027cc8(&data_ov006_021be1a8);
    func_02027ba0(gSave.language);
    func_02026de4(gSave.language);
    func_02026c90(data_ov006_021bce30);
    func_0201f118();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetOption(1, 1);
    func_ov006_021bc3b8(&data_ov006_021be1f0);
    func_ov006_021bcd04(&data_ov006_021be274);
    if (gSharedState.result == 0) {
        data_ov006_021be1f0.unk10 = 0;
    } else {
        int mode = gSharedState.duelResult;
        data_ov006_021be1f0.unk10 = 1;
        data_ov006_021be1f0.unk14 = mode == 1 ? 1 : 0;
    }
    return 1;
}
