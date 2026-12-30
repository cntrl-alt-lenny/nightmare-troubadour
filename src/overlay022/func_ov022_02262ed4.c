#include "game/background_load.h"
#include "game/memory_clear.h"
#include "game/ov022_shared.h"
#include "game/save.h"
#include <nitro/g2.h>
#include "game/scene2d.h"
#include "game/main_shared.h"

extern char *GameText_Get(int id);
extern int sprintf(char *dst, const char *fmt, ...);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void *G2_GetBG3CharPtr(void);
extern void *Vram_GetSubBg1TileBase(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern const char data_ov022_02267c38[];
extern const char data_ov022_02267c50[];
extern const char data_ov022_02267c6c[];
extern const char data_ov022_02267c80[];
extern Ov022_02267e44Part2B40 data_ov022_0226a984;
extern TextState data_02093df0;
extern char data_02097575[];
extern Main_020974a8 data_020974a8;

extern void func_ov022_0225ece4(void);
extern void *func_02006d98(const char *name, int align);
extern void func_ov022_0225f6b4(void);
extern void func_ov022_0225f628(int text);
extern void func_ov022_0225f590(int text);
extern int func_02000d5c(const char *string, int size);
extern BOOL Wireless_Send(int channel, void *buffer, int size);

void func_ov022_02262ed4(void) {
    GraphicsLoadRequest upper;
    GraphicsLoadRequest frame;
    u16 palette[16];
    GraphicsLoadRequest background;
    char buffer[32];
    u16 packet;
    void *file;
    char *tiles;
    int i;
    u32 planes;
    Ov022_02267e44 *scene = &data_ov022_02267e44;

    func_ov022_0225ece4();
    REG_BG3CNT = (REG_BG3CNT & ~3) | 3;
    REG_BG3OFS = 0xc00000;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267c38, 4);
    func_0201bafc(&upper);
    upper.file = file;
    upper.layer = 3;
    upper.tileOffset = 0x40;
    upper.map = 0;
    upper.extendedSlot = 3;
    upper.useExtendedPalette = 1;
    upper.paletteOffset = 0;
    GraphicsLoad_Run(&upper);
    func_02006d70(file);
    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 8) << 8);

    func_ov022_0225f6b4();
    func_ov022_0225f628(15);
    func_ov022_0225f590(23);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~15) << 8);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x48c;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    file = func_02006d98(data_ov022_02267c50, 4);
    func_0201bafc(&frame);
    frame.file = file;
    frame.layer = 7;
    frame.tileOffset = 0x40;
    frame.map = 0;
    frame.extendedSlot = 2;
    frame.useExtendedPalette = 1;
    frame.paletteOffset = 0;
    GraphicsLoad_Run(&frame);
    func_02006d70(file);

    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(0), 0x20);
    Palette_MakeGradient(palette, 0, 0x7fff);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(1), 0x20);

    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 1;
    REG_DB_BG1OFS = 0x1fa0000;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x208;
    MI_CpuClearFast(G2S_GetBG1ScrPtr(), 0x800);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | 3;
    REG_DB_BG3OFS = 0xc00000;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2S_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267c38, 4);
    func_0201bafc(&background);
    background.file = file;
    background.layer = 8;
    background.tileOffset = 0x40;
    background.map = 0;
    background.extendedSlot = 3;
    background.useExtendedPalette = 1;
    background.paletteOffset = 0;
    GraphicsLoad_Run(&background);
    func_02006d70(file);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 14) << 8);
    func_ov022_0225f470(&data_ov022_0226a984, data_ov022_02267c6c, 2, 0, 1);

    tiles = (char *)Vram_GetSubBg1TileBase() + 0x20;
    Text_InitArea(&data_02093df0, 16, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_SetWidthModeForLanguage(gSave.unk5cc_3);
    Text_DrawWithOutline(&data_02093df0, data_02097575, tiles, 7, 2, 12);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 41, 1, 0);

    sprintf(buffer, data_ov022_02267c80, GameText_Get(36), data_020974a8.unkf4);
    tiles = (char *)Vram_GetSubBg1TileBase() + 0x420;
    Text_InitArea(&data_02093df0, 16, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_DrawWithOutline(&data_02093df0, buffer, tiles, 6, 1, 12);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 131, 33, 0);

    Text_InitArea(&data_02093df0, 15, 2);
    for (i = 0; i < 5; i++) {
        char *text = GameText_Get(i + 0xe2);
        int x;

        char *menuTiles = (char *)Vram_GetSubBg1TileBase() + 0x2020 + i * 0x3c0;
        MI_CpuClearFast(menuTiles, 0x3c0);
        x = (112 - func_02000d5c(text, 12)) / 2;
        if (x <= 0) {
            x = 0;
        }
        Text_DrawWithOutline(&data_02093df0, text, menuTiles, x + 1, 1, 12);
        if (i < 4) {
            Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + (9 + 3 * i) * 32 + 14, 257 + 30 * i, 0);
        }
    }
    scene->unk1fc = scene->unk200 = 0;
    scene->unk1f0 = 0;
    scene->unk1f4 = scene->unk1f8 = 0;
    packet = 2;
    Wireless_Send(3, &packet, sizeof(packet));
}
