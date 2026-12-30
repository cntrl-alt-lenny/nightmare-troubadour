#include "game/card_files.h"
#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/ov010_shared.h"
#include "../game/save.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

typedef struct Struct_ov010_021bfc3c Struct_ov010_021bfc3c;

extern u32 data_02092534;
extern u32 data_02067004;
extern CardFiles data_ov010_021bd7a8;
extern UnkStruct_021ab294 data_ov010_021bd7e4;
extern char data_ov010_021bd7fc[];

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042b78(void);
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
extern void func_02005b14(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027cc8(CardFiles *files);
extern void func_02027ba0(int language);
extern void func_02026de4(int unusedLanguage);
extern void func_02026a6c(UnkStruct_021ab294 *arg0);
extern void func_020269ac(int index);
extern int func_0201f118(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void func_0200eb04(void);
extern int func_0201004c(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);
extern int func_ov010_021bc274(Struct_ov010_021bfc3c *self);
extern int func_ov010_021bc814(Ov010_021bea8c *self);
extern void func_ov010_021bd3f0(Ov010_021bf204 *self);

int func_ov010_021b9264(void) {
    MI_CpuFillFast(MAIN_OAM, 0xc0, 0x400);
    MI_CpuFillFast(SUB_OAM, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast(VRAM_LCDC, 0xa4000);
    func_02042b78();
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
    data_02092534 = 1;
    data_02067004 = 0;
    func_02005b14(4);
    Text_SetWidthModeForLanguage(gSave.language);
    func_02027cc8(&data_ov010_021bd7a8);
    func_02027ba0(gSave.language);
    func_02026de4(gSave.language);
    func_02026a6c(&data_ov010_021bd7e4);
    func_020269ac(gSave.language);
    func_0201f118();
    ScriptPlayer_SetOption(0, 1);
    func_0200eb04();
    func_0201004c(3, 0x10, 0x18000, 0, 0x3000);
    func_ov010_021bc274((Struct_ov010_021bfc3c *)data_ov010_021bd7fc);
    func_ov010_021bc814(&data_ov010_021be404);
    func_ov010_021bd3f0(&data_ov010_021be430);
    return 1;
}
