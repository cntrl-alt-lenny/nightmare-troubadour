#include "game/background_load.h"
#include "game/memory_clear.h"
#include "game/ov000_shared.h"
#include "game/save.h"
#include <nitro/g2.h>
#include <nitro/gx_load.h>
#include "game/scene2d.h"

extern void *G2_GetBG1CharPtr(void);
extern void *G2_GetBG2CharPtr(void);
extern const char data_ov000_0225a5c8[];
extern const char data_ov000_0225a5e0[];
extern const char data_ov000_0225a5f8[];
extern const char data_ov000_0225a610[];
extern u16 data_02060934[];
extern TextState data_02093df0;

extern void *func_02006d98(const char *name, int align);

void func_ov000_021c5e68(void) {
    int group;
    u32 planes;
    char *string;

    REG_BG3CNT = (REG_BG3CNT & ~3) | 3;
    REG_BG3OFS = 0;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x684;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x684;
    {
        GraphicsFile *file = func_02006d98(data_ov000_0225a5c8, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 3;
        load.tileOffset = 0;
        load.map = 0;
        load.extendedSlot = 3;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        load.layer = 8;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    REG_BG2CNT = REG_BG2CNT & ~3;
    REG_BG2OFS = 0;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x410;
    MI_CpuClearFast(G2_GetBG2CharPtr(), 0x20);
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
    {
        GraphicsFile *file = func_02006d98(data_ov000_0225a5e0, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 2;
        load.tileOffset = 0x20;
        load.map = 0x540;
        load.paletteOffset = 0x20;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    REG_BG1CNT = REG_BG1CNT & ~3;
    REG_BG1OFS = 0;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x218;
    MI_CpuClearFast(G2_GetBG1CharPtr(), 0x13a0);
    MI_CpuClearFast(G2_GetBG1ScrPtr(), 0x800);
    GX_LoadBGPltt(data_02060934, 0, 0x20);
    group = (data_ov000_0225dcc4.unk40 + 1) / 2;
    Text_InitArea(&data_02093df0, 0x14, 3);
    string = GameText_Get(group * 2 + 0xf1);
    Text_Draw(&data_02093df0, string, (char *)G2_GetBG1CharPtr() + 0x20, 4, 6, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG1ScrPtr() + 0xa0, 1, 0);
    Text_InitArea(&data_02093df0, 0x20, 3);
    string = GameText_Get(group * 2 + 0xf2);
    Text_DrawWithOutline(&data_02093df0, string, (char *)G2_GetBG1CharPtr() + 0x7a0, 12, 5, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG1ScrPtr() + 0x2a0, 0x3d, 0);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x490;
    {
        GraphicsFile *file = func_02006d98(data_ov000_0225a5f8, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 7;
        load.tileOffset = 0;
        load.map = 0;
        load.paletteOffset = 0;
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    if (gSave.language == 0) {
        REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
        REG_DB_BG1OFS = 0;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x298;
        {
            GraphicsFile *file = func_02006d98(data_ov000_0225a610, 4);
            GraphicsLoadRequest load;

            func_0201bafc(&load);
            load.file = file;
            load.layer = 6;
            load.tileOffset = 0;
            load.map = 0;
            load.extendedSlot = 1;
            load.useExtendedPalette = 1;
            load.paletteOffset = 0;
            GraphicsLoad_Run(&load);
            func_02006d70(file);
        }
    }
    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0xe) << 8);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 0xc) << 8);
}
