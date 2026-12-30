#include "game/memory_clear.h"
#include "game/ov000_curve.h"
#include <nitro/g2.h>
#include "game/ov022_shared.h"
#include "game/background_load.h"
#include "game/scene2d.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;
typedef struct GraphicsFile GraphicsFile;

extern TextState data_02093df0;
extern u16 data_02060934[];
extern const char data_ov022_02267b94[];
extern const char data_ov022_02267bac[];
extern const char data_ov022_02267bc4[];
extern const char data_ov022_02267bdc[];
extern const char data_ov022_02267bf4[];
extern const char data_ov022_02267c0c[];
extern const char data_ov022_02267c24[];
extern u16 data_ov022_0226906c[];
extern u16 data_ov022_0226976c[];
extern u16 data_ov022_02269e6c[];
extern u16 data_ov022_0226a2ec[];
extern u16 data_ov022_0226a5ec[];

extern void func_ov022_0225ece4(void);
extern void *G2_GetBG3CharPtr(void);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG1CharPtr(void);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void GX_DispOn(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *Vram_GetSubBg1TileBase(void);
extern char *GameText_Get(int id);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

void func_ov022_022618f8(void) {
    GraphicsLoadRequest upper;
    GraphicsLoadRequest overlay;
    u16 palette[16];
    GraphicsLoadRequest panel;
    u16 subPalette[16];
    GraphicsLoadRequest buttons;
    GraphicsLoadRequest lower;
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    void *file;
    u32 planes;
    int i;

    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~14) << 8);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~7) << 8);
    func_ov022_0225ece4();

    REG_BG3CNT = (REG_BG3CNT & ~3) | 3;
    REG_BG3OFS = 0xc00000;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267b94, 4);
    func_0201bafc(&upper);
    upper.file = file;
    upper.layer = 3;
    upper.tileOffset = 0x40;
    upper.map = 0;
    upper.paletteOffset = 0;
    upper.extendedSlot = 3;
    upper.useExtendedPalette = 1;
    GraphicsLoad_Run(&upper);
    func_02006d70(file);

    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG2OFS = 0;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x48c;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
    file = func_02006d98(data_ov022_02267bac, 4);
    func_0201bafc(&overlay);
    overlay.file = file;
    overlay.layer = 2;
    overlay.tileOffset = 0x40;
    overlay.map = 0;
    overlay.paletteOffset = 0;
    overlay.extendedSlot = 2;
    overlay.useExtendedPalette = 1;
    GraphicsLoad_Run(&overlay);
    func_02006d70(file);

    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, BG_PALETTE(0), 0x20);
    MIi_CpuCopyFast(data_02060934, BG_PALETTE(1), 0x20);

    REG_BG1CNT = (REG_BG1CNT & ~3) | 1;
    REG_BG1OFS = 0;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x208;
    MI_CpuClearFast(G2_GetBG1ScrPtr(), 0x800);

    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x448c;
    MI_CpuClearFast(G2_GetBG2CharPtr(), 0x40);
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x1000);
    file = func_02006d98(data_ov022_02267bc4, 4);
    func_0201bafc(&panel);
    panel.file = file;
    panel.layer = 7;
    panel.tileOffset = 0x5040;
    panel.mapBuffer = data_ov022_0226906c;
    panel.extendedSlot = 2;
    panel.useExtendedPalette = 1;
    panel.paletteOffset = 0;
    GraphicsLoad_Run(&panel);
    func_02006d70(file);

    file = func_02006d98(data_ov022_02267bdc, 4);
    func_0201bafc(&panel);
    panel.file = file;
    panel.layer = 7;
    panel.tileOffset = 0x7840;
    panel.mapBuffer = data_ov022_0226976c;
    panel.extendedSlot = 2;
    panel.useExtendedPalette = 1;
    panel.paletteOffset = 0x400;
    GraphicsLoad_Run(&panel);
    func_02006d70(file);

    file = func_02006d98(data_ov022_02267bf4, 4);
    func_0201bafc(&panel);
    panel.file = file;
    panel.layer = 7;
    panel.tileOffset = 0x9840;
    panel.mapBuffer = data_ov022_02269e6c;
    panel.extendedSlot = 2;
    panel.useExtendedPalette = 1;
    panel.paletteOffset = 0x200;
    GraphicsLoad_Run(&panel);
    func_02006d70(file);

    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4208;
    MI_CpuClearFast(G2_GetBG1CharPtr(), 0x20);
    MI_CpuClearFast(G2S_GetBG1ScrPtr(), 0x1000);
    Palette_MakeGradient(subPalette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(subPalette, DB_BG_PALETTE(0), 0x20);

    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 1;
    REG_DB_BG0OFS = 0;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x8c;
    MI_CpuClearFast(G2S_GetBG0ScrPtr(), 0x800);
    file = func_02006d98(data_ov022_02267c0c, 4);
    func_0201bafc(&buttons);
    buttons.file = file;
    buttons.layer = 5;
    buttons.tileOffset = 0x40;
    buttons.mapBuffer = data_ov022_0226a2ec;
    buttons.extendedSlot = 0;
    buttons.useExtendedPalette = 1;
    buttons.paletteOffset = 0;
    GraphicsLoad_Run(&buttons);
    func_02006d70(file);
    MIi_CpuCopyFast(data_ov022_0226a5ec, G2S_GetBG0ScrPtr() + 0x280, 0x100);
    scene->unk80 = scene->unk84 = 0;

    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | 3;
    REG_DB_BG3OFS = 0xc00000;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2S_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267b94, 4);
    func_0201bafc(&lower);
    lower.file = file;
    lower.layer = 8;
    lower.tileOffset = 0x40;
    lower.map = 0;
    lower.paletteOffset = 0;
    lower.extendedSlot = 3;
    lower.useExtendedPalette = 1;
    GraphicsLoad_Run(&lower);
    func_02006d70(file);

    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes |14) << 8);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes |15) << 8);
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    Text_InitArea(&data_02093df0, 21, 2);
    for (i = 0; i < 5; i++) {
        char *tiles = (char *)Vram_GetSubBg1TileBase() + 0x20 + i * 0x540;

        MI_CpuClearFast(tiles, 0x540);
        Text_DrawWithOutline(&data_02093df0, GameText_Get(i + 0xd3), tiles, 1, 3, 12);
    }
    func_ov022_0225f470(&scene->unk2B40, data_ov022_02267c24, 2, 0, 1);
    MI_CpuClear32(scene->unk13c, 0xa0);
    scene->unk74 = 0;
    scene->unk8c = -1;
    scene->unk90 = -1;
    scene->unk94 = -1;
    scene->unk84 = 0;
    scene->unk7c = 2;
    func_ov000_021b6ccc(&scene->unk1dc, 238, 0, 18, 160, 13, 23, scene->unk7c * 8, 20);
}
