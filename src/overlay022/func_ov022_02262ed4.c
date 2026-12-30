#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;
typedef struct TextState TextState;
typedef struct GraphicsFile GraphicsFile;

typedef struct {
    GraphicsFile *file;
    char pad4[4];
    void *map;
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u32 unk18 : 14;
    u32 extendedSlot : 3;
    char pad1c[8];
} GraphicsLoadRequest;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    char unk10[0x80];
    void *unk90[2];
} Unk_0225f470;

typedef struct {
    int unk0;
    u32 language : 3;
    u32 unk4_3 : 29;
    char pad8[0x5c4];
    unsigned char unk5cc : 3;
    unsigned char unk5cc_3 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0xf4];
    u16 unkf4;
} Unk_020974a8;

typedef struct {
    char pad0[0x1f0];
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
} UnkOv022_02267e44;

extern const char data_ov022_02267c38[];
extern const char data_ov022_02267c50[];
extern const char data_ov022_02267c6c[];
extern const char data_ov022_02267c80[];
extern Unk_0225f470 data_ov022_0226a984;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;
extern char data_02097575[];
extern Unk_020974a8 data_020974a8;
extern UnkOv022_02267e44 data_ov022_02267e44;

extern void func_ov022_0225ece4(void);
extern void *G2_GetBG3CharPtr(void);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_ov022_0225f6b4(void);
extern void func_ov022_0225f628(int text);
extern void func_ov022_0225f590(int text);
extern void *G2S_GetBG2ScrPtr(void);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void func_ov022_0225f470(Unk_0225f470 *arg0, const char *path, int engine, int arg3, int arg4);
extern void *Vram_GetSubBg1TileBase(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *GameText_Get(int id);
extern int sprintf(char *dst, const char *fmt, ...);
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
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;

    func_ov022_0225ece4();
    *(volatile u16 *)0x400000e = (*(volatile u16 *)0x400000e & ~3) | 3;
    *(volatile u32 *)0x400001c = 0xc00000;
    *(volatile u16 *)0x400000e = (*(volatile u16 *)0x400000e & 0x43) | 0x684;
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
    planes = (*(volatile u32 *)0x4000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x4000000 = (*(volatile u32 *)0x4000000 & ~0x1f00) | ((planes | 8) << 8);

    func_ov022_0225f6b4();
    func_ov022_0225f628(15);
    func_ov022_0225f590(23);
    planes = (*(volatile u32 *)0x4001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & ~0x1f00) | ((planes & ~15) << 8);
    *(volatile u16 *)0x400100c = (*(volatile u16 *)0x400100c & ~3) | 3;
    *(volatile u32 *)0x4001018 = 0;
    *(volatile u16 *)0x400100c = (*(volatile u16 *)0x400100c & 0x43) | 0x48c;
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
    MIi_CpuCopyFast(palette, (void *)0x5000400, 0x20);
    Palette_MakeGradient(palette, 0, 0x7fff);
    MIi_CpuCopyFast(palette, (void *)0x5000420, 0x20);

    *(volatile u16 *)0x400100a = (*(volatile u16 *)0x400100a & ~3) | 1;
    *(volatile u32 *)0x4001014 = 0x1fa0000;
    *(volatile u16 *)0x400100a = (*(volatile u16 *)0x400100a & 0x43) | 0x208;
    MI_CpuClearFast(G2S_GetBG1ScrPtr(), 0x800);
    *(volatile u16 *)0x400100e = (*(volatile u16 *)0x400100e & ~3) | 3;
    *(volatile u32 *)0x400101c = 0xc00000;
    *(volatile u16 *)0x400100e = (*(volatile u16 *)0x400100e & 0x43) | 0x684;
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
    planes = (*(volatile u32 *)0x4001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & ~0x1f00) | ((planes | 14) << 8);
    func_ov022_0225f470(&data_ov022_0226a984, data_ov022_02267c6c, 2, 0, 1);

    tiles = (char *)Vram_GetSubBg1TileBase() + 0x20;
    Text_InitArea(&data_02093df0, 16, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_SetWidthModeForLanguage(data_02096fa8.unk5cc_3);
    Text_DrawWithOutline(&data_02093df0, data_02097575, tiles, 7, 2, 12);
    Text_SetWidthModeForLanguage(data_02096fa8.language);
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
