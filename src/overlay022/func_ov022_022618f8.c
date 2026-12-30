#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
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
    u16 unk14_4 : 1;
    u16 pad14_5 : 11;
    u32 pad18 : 14;
    u32 unk18_14 : 3;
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
    u32 active : 1;
    u32 shown : 1;
    u32 unk0_2 : 4;
    u32 x : 9;
    u32 y : 9;
    u32 width : 8;
    u8 height;
    u8 arrowHeight;
    u8 thumbHeight;
    u8 pad7;
    u16 value;
    u16 total;
    u32 page : 8;
    u32 unkc_8 : 9;
    u32 thumbY : 9;
    u32 unkc_26 : 6;
    int unk10;
} Ov000Curve;

typedef struct {
    char pad0[0x74];
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    char pad88[4];
    int unk8c;
    int unk90;
    int unk94;
    char pad98[0xa4];
    int unk13c[40];
    Ov000Curve unk1dc;
    char pad1f0[0x2950];
    Unk_0225f470 unk2b40;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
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
extern int G2_GetBG3CharPtr(void);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int G2_GetBG2ScrPtr(void);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void *G2_GetBG1ScrPtr(void);
extern int G2_GetBG2CharPtr(void);
extern int G2S_GetBG2ScrPtr(void);
extern int G2_GetBG1CharPtr(void);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void GX_DispOn(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *Vram_GetSubBg1TileBase(void);
extern char *GameText_Get(int id);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void func_ov022_0225f470(Unk_0225f470 *arg0, const char *path, int engine, int arg3, int arg4);
extern void func_ov000_021b6ccc(Ov000Curve *bar, int x, int y, int width, int height,
    int arrowHeight, int thumbHeight, int total, int page);

void func_ov022_022618f8(void) {
    GraphicsLoadRequest upper;
    GraphicsLoadRequest overlay;
    u16 palette[16];
    GraphicsLoadRequest panel;
    u16 subPalette[16];
    GraphicsLoadRequest buttons;
    GraphicsLoadRequest lower;
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    void *file;
    u32 planes;
    int i;

    planes = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((planes & ~14) << 8);
    planes = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((planes & ~7) << 8);
    func_ov022_0225ece4();

    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 3;
    *(volatile u32 *)0x0400001c = 0xc00000;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x684;
    MI_CpuClearFast((void *)G2_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267b94, 4);
    func_0201bafc(&upper);
    upper.file = file;
    upper.layer = 3;
    upper.tileOffset = 0x40;
    upper.map = 0;
    upper.paletteOffset = 0;
    upper.unk18_14 = 3;
    upper.unk14_4 = 1;
    GraphicsLoad_Run(&upper);
    func_02006d70(file);


    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 1;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x48c;
    MI_CpuClearFast((void *)G2_GetBG2ScrPtr(), 0x800);
    file = func_02006d98(data_ov022_02267bac, 4);
    func_0201bafc(&overlay);
    overlay.file = file;
    overlay.layer = 2;
    overlay.tileOffset = 0x40;
    overlay.map = 0;
    overlay.paletteOffset = 0;
    overlay.unk18_14 = 2;
    overlay.unk14_4 = 1;
    GraphicsLoad_Run(&overlay);
    func_02006d70(file);

    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, (void *)0x05000000, 0x20);
    MIi_CpuCopyFast(data_02060934, (void *)0x05000020, 0x20);

    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 1;
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & 0x43) | 0x208;
    MI_CpuClearFast(G2_GetBG1ScrPtr(), 0x800);

    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 3;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x448c;
    MI_CpuClearFast((void *)G2_GetBG2CharPtr(), 0x40);
    MI_CpuClearFast((void *)G2S_GetBG2ScrPtr(), 0x1000);
    file = func_02006d98(data_ov022_02267bc4, 4);
    func_0201bafc(&panel);
    panel.file = file;
    panel.layer = 7;
    panel.tileOffset = 0x5040;
    panel.map = data_ov022_0226906c;
    panel.unk18_14 = 2;
    panel.unk14_4 = 1;
    panel.paletteOffset = 0;
    GraphicsLoad_Run(&panel);
    func_02006d70(file);

    file = func_02006d98(data_ov022_02267bdc, 4);
    func_0201bafc(&panel);
    panel.file = file;
    panel.layer = 7;
    panel.tileOffset = 0x7840;
    panel.map = data_ov022_0226976c;
    panel.unk18_14 = 2;
    panel.unk14_4 = 1;
    panel.paletteOffset = 0x400;
    GraphicsLoad_Run(&panel);
    func_02006d70(file);

    file = func_02006d98(data_ov022_02267bf4, 4);
    func_0201bafc(&panel);
    panel.file = file;
    panel.layer = 7;
    panel.tileOffset = 0x9840;
    panel.map = data_ov022_02269e6c;
    panel.unk18_14 = 2;
    panel.unk14_4 = 1;
    panel.paletteOffset = 0x200;
    GraphicsLoad_Run(&panel);
    func_02006d70(file);


    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 2;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & 0x43) | 0x4208;
    MI_CpuClearFast((void *)G2_GetBG1CharPtr(), 0x20);
    MI_CpuClearFast(G2S_GetBG1ScrPtr(), 0x1000);
    Palette_MakeGradient(subPalette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(subPalette, (void *)0x05000400, 0x20);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 1;
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & 0x43) | 0x8c;
    MI_CpuClearFast(G2S_GetBG0ScrPtr(), 0x800);
    file = func_02006d98(data_ov022_02267c0c, 4);
    func_0201bafc(&buttons);
    buttons.file = file;
    buttons.layer = 5;
    buttons.tileOffset = 0x40;
    buttons.map = data_ov022_0226a2ec;
    buttons.unk18_14 = 0;
    buttons.unk14_4 = 1;
    buttons.paletteOffset = 0;
    GraphicsLoad_Run(&buttons);
    func_02006d70(file);
    MIi_CpuCopyFast(data_ov022_0226a5ec, G2S_GetBG0ScrPtr() + 0x280, 0x100);
    scene->unk80 = scene->unk84 = 0;

    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0xc00000;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x684;
    MI_CpuClearFast(G2S_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267b94, 4);
    func_0201bafc(&lower);
    lower.file = file;
    lower.layer = 8;
    lower.tileOffset = 0x40;
    lower.map = 0;
    lower.paletteOffset = 0;
    lower.unk18_14 = 3;
    lower.unk14_4 = 1;
    GraphicsLoad_Run(&lower);
    func_02006d70(file);

    planes = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((planes |14) << 8);
    planes = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((planes |15) << 8);
    GX_DispOn();
    *(volatile u32 *)0x04001000 |= 0x10000;
    Text_InitArea(&data_02093df0, 21, 2);
    for (i = 0; i < 5; i++) {
        char *tiles = (char *)Vram_GetSubBg1TileBase() + 0x20 + i * 0x540;

        MI_CpuClearFast(tiles, 0x540);
        Text_DrawWithOutline(&data_02093df0, GameText_Get(i + 0xd3), tiles, 1, 3, 12);
    }
    func_ov022_0225f470(&scene->unk2b40, data_ov022_02267c24, 2, 0, 1);
    MI_CpuClear32(scene->unk13c, 0xa0);
    scene->unk74 = 0;
    scene->unk8c = -1;
    scene->unk90 = -1;
    scene->unk94 = -1;
    scene->unk84 = 0;
    scene->unk7c = 2;
    func_ov000_021b6ccc(&scene->unk1dc, 238, 0, 18, 160, 13, 23, scene->unk7c * 8, 20);
}
