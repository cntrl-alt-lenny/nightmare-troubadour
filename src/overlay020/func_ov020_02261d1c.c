#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 12;
    u16 unk16;
    int unk18;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x4c];
    int unk4c;
} Ov020Results;

typedef struct {
    int unk0;
    u32 language : 3;
} Struct_02096fa8;

typedef struct {
    u8 codes[3];
} Ov020ResultDigit;

typedef struct TextState TextState;

extern const char data_ov020_0227ec08[];
extern const char data_ov020_0227ec24[];
extern u16 data_02060934[];
extern Ov020ResultDigit data_ov020_0227e7b8;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern char *DialogText_Get(int index);
extern int func_02000d5c(const char *string, int size);
extern int func_ov020_02261fcc(char *string, int tileOffset);

void func_ov020_02261d1c(Ov020Results *results) {
    GraphicsLoadRequest load;
    u16 palette[16];
    char *tiles;
    char *digitTiles;
    int i;

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227ec08, 4);
    load.layer = 9;
    load.tileOffset = 0xcf00;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227ec24, 4);
    load.layer = 9;
    load.tileOffset = 0xd880;
    load.paletteOffset = 0x120;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    MIi_CpuCopyFast(data_02060934, (void *)0x50006a0, 0x20);
    Palette_MakeGradient(palette, 0x3ff, 0);
    MIi_CpuCopyFast(palette, (void *)0x50006c0, 0x20);
    MIi_CpuCopyFast(palette, (void *)0x5000420, 0x20);
    Palette_MakeGradient(palette, 0x27e0, 0);
    MIi_CpuCopyFast(palette, (void *)0x50006e0, 0x20);
    MIi_CpuCopyFast(palette, (void *)0x5000440, 0x20);
    Palette_MakeGradient(palette, 0, 0x3ff);
    MIi_CpuCopyFast(palette, (void *)0x5000460, 0x20);
    Palette_MakeGradient(palette, 0, 0x27e0);
    MIi_CpuCopyFast(palette, (void *)0x5000480, 0x20);

    tiles = (char *)0x6600000;
    digitTiles = tiles + 0xde80;
    MI_CpuClearFast(digitTiles, 0x500);
    Text_SetWidthModeForLanguage(0);
    for (i = 0; i < 10; i++) {
        Ov020ResultDigit digit = data_ov020_0227e7b8;

        digit.codes[1] += i;
        Text_InitArea(&data_02093df0, 2, 2);
        Text_DrawWithOutline(&data_02093df0, (char *)&digit, digitTiles + i * 0x80, 1, 2, 12);
    }

    Text_SetWidthModeForLanguage(data_02096fa8.language);
    func_ov020_02261fcc(DialogText_Get(0x253), 0xda80);
    results->unk4c = func_02000d5c(DialogText_Get(0x253), 12);
    func_ov020_02261fcc(DialogText_Get(0x255), 0xe380);
    func_ov020_02261fcc(DialogText_Get(0x254), 0xe780);
}
