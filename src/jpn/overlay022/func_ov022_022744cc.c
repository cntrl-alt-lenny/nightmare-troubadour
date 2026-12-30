#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/shared_scene.h"
#include <nitro/g2.h>
#include "../game/scene2d.h"

typedef struct TextState TextState;

extern const char data_ov022_0227c8a8[];
extern const char data_ov022_0227c8c0[];
extern u16 data_0205fc08[];
extern TextState data_020924d0;
extern char data_020933e8[];
extern char data_020933ea[];

extern void *G2_GetBG1CharPtr(void);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Text_InitArea(TextState *text, int width, int height);
extern BOOL Wireless_IsParent(void);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *GameText_Get(int id);
extern int sprintf(char *dst, const char *fmt, ...);

void func_ov022_022744cc(void) {
    GraphicsLoadRequest load;
    u16 palette[16];
    char string[0x20];
    void *file;
    char *tiles;
    u32 planes;

    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~6) << 8);

    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG2OFS = 0;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x48c;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);

    file = func_02006c8c(data_ov022_0227c8a8, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 2;
    load.tileOffset = 0x40;
    load.map = 0;
    load.paletteOffset = 0;
    load.extendedSlot = 2;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c64(file);

    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, BG_PALETTE(0), 0x20);
    MIi_CpuCopyFast(data_0205fc08, BG_PALETTE(0) + 0x10, 0x20);

    REG_BG1CNT = (REG_BG1CNT & ~3) | 1;
    REG_BG1OFS = 0x20000;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x208;
    MI_CpuClearFast(G2_GetBG1CharPtr(), 0x20);
    MI_CpuClearFast(G2_GetBG1ScrPtr(), 0x800);

    tiles = (char *)G2_GetBG1CharPtr() + 0x20;
    Text_InitArea(&data_020924d0, 0x10, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_SetWidthModeForLanguage(data_020933e8[Wireless_IsParent()]);
    Text_DrawWithOutline(&data_020924d0, data_020933ea + Wireless_IsParent() * 0x18, tiles, 7, 1, 12);
    Text_WriteMap(&data_020924d0, (u16 *)G2_GetBG1ScrPtr() + 0x208, 1, 0);

    Text_SetWidthModeForLanguage(gSave.language);
    sprintf(string, data_ov022_0227c8c0, GameText_Get(0x24), gSharedState.unkb90[0]);
    tiles = (char *)G2_GetBG1CharPtr() + 0x420;
    Text_InitArea(&data_020924d0, 0x10, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_DrawWithOutline(&data_020924d0, string, tiles, 4, 1, 12);
    Text_WriteMap(&data_020924d0, (u16 *)G2_GetBG1ScrPtr() + 0x263, 0x21, 0);

    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 6) << 8);
}
