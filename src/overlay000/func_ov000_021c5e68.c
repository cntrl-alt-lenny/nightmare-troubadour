#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

#define REG16(addr) (*(volatile u16 *)(addr))
#define REG32(addr) (*(volatile u32 *)(addr))

typedef struct TextState TextState;
typedef struct GraphicsFile GraphicsFile;

typedef struct {
    GraphicsFile *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 14;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x40];
    int unk40;
} Struct_ov000_0225dcc4;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern const char data_ov000_0225a5c8[];
extern const char data_ov000_0225a5e0[];
extern const char data_ov000_0225a5f8[];
extern const char data_ov000_0225a610[];
extern u16 data_02060934[];
extern Struct_ov000_0225dcc4 data_ov000_0225dcc4;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;

extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern void *G2_GetBG1CharPtr(void);
extern void *G2_GetBG1ScrPtr(void);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern char *GameText_Get(int id);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

void func_ov000_021c5e68(void) {
    int group;
    u32 planes;
    char *string;

    REG16(0x400000e) = (REG16(0x400000e) & ~3) | 3;
    REG32(0x400001c) = 0;
    REG16(0x400000e) = (REG16(0x400000e) & 0x43) | 0x684;
    REG16(0x400100e) = (REG16(0x400100e) & ~3) | 3;
    REG32(0x400101c) = 0;
    REG16(0x400100e) = (REG16(0x400100e) & 0x43) | 0x684;
    {
        GraphicsFile *file = func_02006d98(data_ov000_0225a5c8, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 3;
        load.tileOffset = 0;
        load.map = 0;
        load.unk18_14 = 3;
        load.unk14_4 = 1;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        load.layer = 8;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    REG16(0x400000c) = REG16(0x400000c) & ~3;
    REG32(0x4000018) = 0;
    REG16(0x400000c) = (REG16(0x400000c) & 0x43) | 0x410;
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
    REG16(0x400000a) = REG16(0x400000a) & ~3;
    REG32(0x4000014) = 0;
    REG16(0x400000a) = (REG16(0x400000a) & 0x43) | 0x218;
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
    REG16(0x400100c) = (REG16(0x400100c) & ~3) | 3;
    REG32(0x4001018) = 0;
    REG16(0x400100c) = (REG16(0x400100c) & 0x43) | 0x490;
    {
        GraphicsFile *file = func_02006d98(data_ov000_0225a5f8, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 7;
        load.tileOffset = 0;
        load.map = 0;
        load.paletteOffset = 0;
        load.unk18_14 = 2;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    if (data_02096fa8.unk4_0 == 0) {
        REG16(0x400100a) = (REG16(0x400100a) & ~3) | 3;
        REG32(0x4001014) = 0;
        REG16(0x400100a) = (REG16(0x400100a) & 0x43) | 0x298;
        {
            GraphicsFile *file = func_02006d98(data_ov000_0225a610, 4);
            GraphicsLoadRequest load;

            func_0201bafc(&load);
            load.file = file;
            load.layer = 6;
            load.tileOffset = 0;
            load.map = 0;
            load.unk18_14 = 1;
            load.unk14_4 = 1;
            load.paletteOffset = 0;
            GraphicsLoad_Run(&load);
            func_02006d70(file);
        }
    }
    planes = (REG32(0x4000000) & 0x1f00) >> 8;
    REG32(0x4000000) = (REG32(0x4000000) & ~0x1f00) | ((planes | 0xe) << 8);
    planes = (REG32(0x4001000) & 0x1f00) >> 8;
    REG32(0x4001000) = (REG32(0x4001000) & ~0x1f00) | ((planes | 0xc) << 8);
}
