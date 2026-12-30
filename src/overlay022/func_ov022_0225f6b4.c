#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define BG_PALETTE ((u16 *)0x05000000)

typedef struct TextState TextState;

typedef struct {
    void *file;
    char *spriteData;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 14;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    u8 pad1c[8];
} GraphicsLoadRequest;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct {
    char pad0[0xb90];
    int unkb90;
} Struct_02094160;

extern const char data_ov022_02267b48[];
extern const char data_ov022_02267b60[];
extern u16 data_02060934[];
extern TextState data_02093df0;
extern char data_02094d08[];
extern char data_02094d0a[];
extern Struct_02096fa8 data_02096fa8;
extern Struct_02094160 gSharedState;

extern void *G2_GetBG2ScrPtr(void);
extern void *G2_GetBG1CharPtr(void);
extern void *G2_GetBG1ScrPtr(void);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Text_InitArea(TextState *text, int width, int height);
extern BOOL Wireless_IsParent(void);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *GameText_Get(int id);
extern int sprintf(char *dst, const char *fmt, ...);

void func_ov022_0225f6b4(void) {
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

    file = func_02006d98(data_ov022_02267b48, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 2;
    load.tileOffset = 0x40;
    load.map = 0;
    load.paletteOffset = 0;
    load.unk18_14 = 2;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);

    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, BG_PALETTE, 0x20);
    MIi_CpuCopyFast(data_02060934, BG_PALETTE + 0x10, 0x20);

    REG_BG1CNT = (REG_BG1CNT & ~3) | 1;
    REG_BG1OFS = 0x20000;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x208;
    MI_CpuClearFast(G2_GetBG1CharPtr(), 0x20);
    MI_CpuClearFast(G2_GetBG1ScrPtr(), 0x800);

    tiles = (char *)G2_GetBG1CharPtr() + 0x20;
    Text_InitArea(&data_02093df0, 0x10, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_SetWidthModeForLanguage(data_02094d08[Wireless_IsParent()]);
    Text_DrawWithOutline(&data_02093df0, data_02094d0a + Wireless_IsParent() * 0x18, tiles, 7, 1, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG1ScrPtr() + 0x208, 1, 0);

    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    sprintf(string, data_ov022_02267b60, GameText_Get(0x24), gSharedState.unkb90);
    tiles = (char *)G2_GetBG1CharPtr() + 0x420;
    Text_InitArea(&data_02093df0, 0x10, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_DrawWithOutline(&data_02093df0, string, tiles, 4, 1, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG1ScrPtr() + 0x263, 0x21, 0);

    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 6) << 8);
}
