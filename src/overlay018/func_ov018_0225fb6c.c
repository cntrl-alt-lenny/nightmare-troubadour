#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct GraphicsFile GraphicsFile;

typedef struct {
    u16 unk0, unk2;
} HalfPair;

typedef struct GraphicsLoadRequest {
    GraphicsFile *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    char pad18[8];
    HalfPair unk20;
} GraphicsLoadRequest;

typedef struct {
    u32 width, height;
    char pad8[0x14];
    u8 delay;
    char pad1d[0x17];
} TextState;

typedef struct {
    u8 x, y, width, height;
} Window;

typedef struct {
    Window heading;
    Window window;
} Menu;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    char pad0[0x2c8];
    u32 unk2c8_0 : 8;
    u32 unk2c8_8 : 1;
    u32 unk2c8_9 : 16;
    u32 unk2c8_25 : 7;
    u16 unk2cc;
    int unk2d0, unk2d4, unk2d8;
} Struct_ov018_022602c0;

#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)

extern HalfPair data_ov018_022600a0;
extern const char data_ov018_022602a0[];
extern const u8 data_ov018_022602bc[];
extern Struct_ov018_022602c0 data_ov018_022602c0;
extern Menu data_ov000_021c7c04[];
extern HeapInfo data_02096f64;
extern TextState data_02093df0;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *GameText_Get(int id);
extern char *strcpy(char *dst, const char *src);
extern unsigned char *strcat(unsigned char *dst, const unsigned char *src);

void func_ov018_0225fb6c(char *heading)
{
    GraphicsLoadRequest load;
    char string[0x40];
    HalfPair pair = data_ov018_022600a0;
    GraphicsFile *file;
    char *tiles;
    u16 *map;

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x61c;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x410;
    MI_CpuClearFast(Layer_GetMap(3), 0x800);
    MI_CpuClearFast(Layer_GetMap(3), 0x800);

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov018_022602a0, 4);
    load.layer = 3;
    load.unk20.unk0 = pair.unk0;
    load.unk20.unk2 = pair.unk2;
    load.unk16 |= 0x4000;
    load.map = 0;
    load.tileOffset = 0x20;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    file = load.file;
    func_02007320((Ov000TextureNode *)file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    MI_CpuClearFast(Layer_GetTiles(2), 0x4000);

    tiles = (char *)Layer_GetTiles(2) + 0x20;
    map = Layer_GetMap(2) + (data_ov000_021c7c04[0].heading.x + data_ov000_021c7c04[0].heading.y * 32);
    Text_InitArea(&data_02093df0, 25, 4);
    Text_SetSpacing(&data_02093df0, 0, 14);
    Text_DrawWithOutline(&data_02093df0, heading, tiles, 1, 1, 12);
    Text_WriteMap(&data_02093df0, map, 1, 0);

    tiles = (char *)Layer_GetTiles(2) + 0xca0;
    map = Layer_GetMap(2) + (data_ov000_021c7c04[0].window.x + data_ov000_021c7c04[0].window.y * 32);
    Text_InitArea(&data_02093df0, 13, 8);
    Text_SetSpacing(&data_02093df0, 0, 16);
    strcpy(string, GameText_Get(0x165));
    strcat((u8 *)string, data_ov018_022602bc);
    strcat((u8 *)string, (u8 *)GameText_Get(0x166));
    Text_DrawWithOutline(&data_02093df0, string, tiles, 1, 1, 12);
    Text_WriteMap(&data_02093df0, map, 0x65, 0);

    data_ov018_022602c0.unk2d0 = 1;
    data_ov018_022602c0.unk2d4 = 0;
    data_ov018_022602c0.unk2d8 = 0;
}
