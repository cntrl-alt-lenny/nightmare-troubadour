#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/ov000_curve.h"
#include <nitro/g2.h>
#include "../game/ov022_shared.h"
#include "../game/background_load.h"
#include "../game/scene2d.h"

typedef struct TextState TextState;

typedef struct Ov000Curve Ov000Curve;

extern const char data_ov022_0227ebbc[];
extern const char data_ov022_0227ebd4[];
extern const char data_ov022_0227ebf0[];
extern Ov022_02267e44Part2B40 data_ov022_022818c4;
extern TextState data_02092530;
extern char data_02095cb5[];
extern Ov000Curve data_ov022_0227ff34;

extern void func_ov022_02275d04(void);
extern void *G2_GetBG3CharPtr(void);
extern void *func_02006cbc(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006c94(void *arg0);
extern void func_ov022_022766d4(void);
extern void func_ov022_02276648(int arg0);
extern void func_ov022_022765b0(int arg0);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void *Vram_GetSubBg1TileBase(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void func_ov022_0227b78c(void);
extern int func_ov022_0227bbd4(void);

void func_ov022_0227b270(void) {
    char *tiles;

    func_ov022_02275d04();

    REG_BG3CNT = (REG_BG3CNT & ~3) | 3;
    REG_BG3OFS = 0xc00000;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    {
        void *file = func_02006cbc(data_ov022_0227ebbc, 4);
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = file;
        load.layer = 3;
        load.tileOffset = 0x40;
        load.map = 0;
        load.paletteOffset = 0;
        load.extendedSlot = 3;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    }
    {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    }
    func_ov022_022766d4();
    func_ov022_02276648(0x15);
    func_ov022_022765b0(0x1a);

    {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~0xf) << 8);
    }
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x48c;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    {
        void *file = func_02006cbc(data_ov022_0227ebd4, 4);
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = file;
        load.layer = 7;
        load.tileOffset = 0x40;
        load.map = 0;
        load.paletteOffset = 0;
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    }
    {
        u16 palette[16];

        Palette_MakeGradient(palette, 0x7fff, 0x3128);
        MIi_CpuCopyFast(palette, DB_BG_PALETTE(0), sizeof(palette));
        Palette_MakeGradient(palette, 0x24e6, 0x7fff);
        MIi_CpuCopyFast(palette, DB_BG_PALETTE(1), sizeof(palette));
    }

    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 1;
    REG_DB_BG1OFS = 0x20000;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x208;
    MI_CpuClearFast(G2S_GetBG1ScrPtr(), 0x800);

    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 1;
    REG_DB_BG0OFS = 0x1fe0000;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 8;
    MI_CpuClearFast(G2S_GetBG0ScrPtr(), 0x800);

    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | 3;
    REG_DB_BG3OFS = 0xc00000;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2S_GetBG3CharPtr(), 0x40);
    {
        void *file = func_02006cbc(data_ov022_0227ebbc, 4);
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = file;
        load.layer = 8;
        load.tileOffset = 0x40;
        load.map = 0;
        load.paletteOffset = 0;
        load.extendedSlot = 3;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    }
    {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 0xf) << 8);
    }
    func_ov022_02276490(&data_ov022_022818c4, data_ov022_0227ebf0, 2, 0, 1);

    tiles = (char *)Vram_GetSubBg1TileBase() + 0x20;
    Text_InitArea(&data_02092530, 0x10, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_SetWidthModeForLanguage(gSave.unk5cc_3);
    Text_DrawWithOutline(&data_02092530, data_02095cb5, tiles, 1, 3, 12);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_WriteMap(&data_02092530, G2S_GetBG1ScrPtr() + 0x22, 1, 0);

    data_ov022_0227fd84.unk188 = -6;
    data_ov022_0227fd84.unk184 = 0;
    data_ov022_0227fd84.unk18c = 0;
    func_ov022_0227b78c();
    func_ov000_021b4c2c(&data_ov022_0227ff34, 0xee, 0x16, 0x12, 0x8e, 0xd, 0x17, func_ov022_0227bbd4(), 6);
}
