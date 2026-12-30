#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

typedef struct TextState TextState;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct Unk_0225f470 Unk_0225f470;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    char pad8[0x5c4];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
} Struct_02096fa8;

typedef struct {
    char pad0[0x184];
    int unk184;
    int unk188;
    int unk18c;
} UnkOv022_02268e44;

typedef struct Ov000Curve Ov000Curve;

extern const char data_ov022_02267c88[];
extern const char data_ov022_02267ca0[];
extern const char data_ov022_02267cbc[];
extern Unk_0225f470 data_ov022_0226a984;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;
extern char data_02097575[];
extern UnkOv022_02268e44 data_ov022_02268e44;
extern Ov000Curve data_ov022_02268ff4;

extern void func_ov022_0225ece4(void);
extern void *G2_GetBG3CharPtr(void);
extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_ov022_0225f6b4(void);
extern void func_ov022_0225f628(int arg0);
extern void func_ov022_0225f590(int arg0);
extern void *G2S_GetBG2ScrPtr(void);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void func_ov022_0225f470(Unk_0225f470 *arg0, const char *name, int arg2, int arg3, int arg4);
extern void *Vram_GetSubBg1TileBase(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void func_ov022_022647f4(void);
extern int func_ov022_02264c3c(void);
extern void func_ov000_021b6ccc(Ov000Curve *bar, int x, int y, int width, int height, int arrowHeight, int thumbHeight, int total, int page);


void func_ov022_022642d8(void) {
    char *tiles;

    func_ov022_0225ece4();

    REG_BG3CNT = (REG_BG3CNT & ~3) | 3;
    REG_BG3OFS = 0xc00000;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x684;
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    {
        void *file = func_02006d98(data_ov022_02267c88, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 3;
        load.tileOffset = 0x40;
        load.map = 0;
        load.paletteOffset = 0;
        load.unk18_14 = 3;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    }
    func_ov022_0225f6b4();
    func_ov022_0225f628(0x15);
    func_ov022_0225f590(0x1a);

    {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~0xf) << 8);
    }
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x48c;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    {
        void *file = func_02006d98(data_ov022_02267ca0, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 7;
        load.tileOffset = 0x40;
        load.map = 0;
        load.paletteOffset = 0;
        load.unk18_14 = 2;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    {
        u16 palette[16];

        Palette_MakeGradient(palette, 0x7fff, 0x3128);
        MIi_CpuCopyFast(palette, (void *)0x05000400, sizeof(palette));
        Palette_MakeGradient(palette, 0x24e6, 0x7fff);
        MIi_CpuCopyFast(palette, (void *)0x05000420, sizeof(palette));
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
        void *file = func_02006d98(data_ov022_02267c88, 4);
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = file;
        load.layer = 8;
        load.tileOffset = 0x40;
        load.map = 0;
        load.paletteOffset = 0;
        load.unk18_14 = 3;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }
    {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 0xf) << 8);
    }
    func_ov022_0225f470(&data_ov022_0226a984, data_ov022_02267cbc, 2, 0, 1);

    tiles = (char *)Vram_GetSubBg1TileBase() + 0x20;
    Text_InitArea(&data_02093df0, 0x10, 2);
    MI_CpuClearFast(tiles, 0x400);
    Text_SetWidthModeForLanguage(data_02096fa8.unk5cc_3);
    Text_DrawWithOutline(&data_02093df0, data_02097575, tiles, 1, 3, 12);
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 0x22, 1, 0);

    data_ov022_02268e44.unk188 = -6;
    data_ov022_02268e44.unk184 = 0;
    data_ov022_02268e44.unk18c = 0;
    func_ov022_022647f4();
    func_ov000_021b6ccc(&data_ov022_02268ff4, 0xee, 0x16, 0x12, 0x8e, 0xd, 0x17, func_ov022_02264c3c(), 6);
}
