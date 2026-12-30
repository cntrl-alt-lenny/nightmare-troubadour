#include "game/card_files.h"
#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/ov003_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char padC[0xaf0];
    int unkAFC;
    int unkB00;
    int unkB04;
} UnkStruct;

typedef struct {
    char pad0[0x68];
    int unk68;
} Unk_021bb224;

extern u32 data_02092534;
extern u32 data_02067004;
extern CardFiles data_ov003_021b8448;
extern char data_ov003_021b8490[];

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042b78(void);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern void func_02005b14(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027cc8(CardFiles *files);
extern void func_02027ba0(int language);
extern int func_0201f118(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void func_0200eb04(void);
extern int func_0201004c(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);
extern int func_ov003_021b4dbc(UnkStruct *self);

int func_ov003_021b4350(void) {
    MI_CpuFillFast(MAIN_OAM, 0xc0, 0x400);
    MI_CpuFillFast(SUB_OAM, 0xc0, 0x400);
    MI_CpuClearFast(BG_PALETTE(0), 0x400);
    MI_CpuClearFast(DB_BG_PALETTE(0), 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast(VRAM_LCDC, 0xa4000);
    func_02042b78();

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
    func_02027cc8(&data_ov003_021b8448);
    func_02027ba0(gSave.language);
    func_0201f118();
    ScriptPlayer_SetOption(0, 1);
    func_0200eb04();
    func_0201004c(3, 0x10, 0x18000, 0, 0x3000);
    func_ov003_021b4dbc((UnkStruct *)data_ov003_021b8490);
    func_ov003_021b5c10(&data_ov003_021b8fa4, 1);
    func_ov003_021b57fc(&data_ov003_021b8fa4, 1);
    return 1;
}
