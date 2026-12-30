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
    u32 : 0;
    u32 : 14;
    u32 extendedSlot : 3;
    char pad1c[8];
} GraphicsLoadRequest;

typedef struct {
    int unk0, unk4, unk8, unkc;
    char unk10[0x80];
    void *unk90[2];
} Unk_0225f470;

typedef struct {
    void *unk0, *unk4, *unk8, *unkC;
    char unk10[0x54];
} Unk_ov021_0225f894;

typedef struct {
    char pad0[0x11c4];
    int unk11c4[2];
    int unk11cc[2][7];
    int unk1204[2];
    int unk120c[2];
    int unk1214[2];
    int unk121c;
    char pad1220[8];
    u16 unk1228[2][0x280];
    u16 unk1c28[0x280];
    u16 unk2128[0x80];
    u16 unk2228[2][0x80];
    char pad2428[0x718];
    Unk_0225f470 unk2b40;
    char pad2bd8[0x10];
    Unk_ov021_0225f894 unk2be8;
} UnkOv022_02267e44;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    char pad8[0x5c4];
    unsigned char unk5cc_0 : 3;
    unsigned char unk5cc_3 : 3;
} Struct_02096fa8;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern const char data_ov022_02267d7c[];
extern const char data_ov022_02267d8c[];
extern const char data_ov022_02267da4[];
extern const char data_ov022_02267dbc[];
extern const char data_ov022_02267dd8[];
extern const char data_ov022_02267df4[];
extern u16 data_02060934[];
extern TextState data_02093df0;
extern char data_02094d08[];
extern char data_02094d0a[];
extern Struct_02096fa8 data_02096fa8;
extern char data_02097575[];

extern void func_ov022_022675c0(void);
extern void func_ov022_0225f214(Unk_ov021_0225f894 *arg0, const char *name);
extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_ov022_0226797c(int screen);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void func_ov022_0225f470(Unk_0225f470 *arg0, const char *path, int engine, int arg3, int arg4);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *Vram_GetSubBg1TileBase(void);
extern BOOL Wireless_IsParent(void);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void func_ov022_02267260(int isShown);
extern void Ov022_LoadTradeCard(int slot, int card);

void func_ov022_02266bd4(void) {
    GraphicsLoadRequest upper, lower;
    u16 palette[16];
    GraphicsLoadRequest background;
    void *file;
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    int j, player, i;
    u32 planes;
    int parent;

    for (j = 0; j < 2; j++) {
        scene->unk1204[j] = 0;
        scene->unk120c[j] = 0;
        scene->unk1214[j] = 0;
        scene->unk121c = 0;
    }
    func_ov022_022675c0();
    func_ov022_0225f214(&scene->unk2be8, data_ov022_02267d7c);

    *(volatile u16 *)0x400000e = (*(volatile u16 *)0x400000e & ~3) | 3;
    *(volatile u32 *)0x400001c = 0;
    *(volatile u16 *)0x400000e = (*(volatile u16 *)0x400000e & 0x43) | 0x684;
    file = func_02006d98(data_ov022_02267d8c, 4);
    func_0201bafc(&upper);
    upper.layer = 3;
    upper.tileOffset = 0;
    upper.map = 0;
    upper.file = file;
    upper.paletteOffset = 0;
    upper.extendedSlot = 3;
    upper.useExtendedPalette = 1;
    GraphicsLoad_Run(&upper);
    func_02006d70(file);
    planes = (*(volatile u32 *)0x4000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x4000000 = (*(volatile u32 *)0x4000000 & ~0x1f00) | ((planes | 8) << 8);
    planes = (*(volatile u32 *)0x4001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & ~0x1f00) | ((planes & ~7) << 8);

    *(volatile u16 *)0x400100c = (*(volatile u16 *)0x400100c & ~3) | 3;
    *(volatile u32 *)0x4001018 = 0;
    *(volatile u16 *)0x400100c = (*(volatile u16 *)0x400100c & 0x43) | 0x48c;
    func_0201bafc(&lower);
    lower.file = func_02006d98(data_ov022_02267da4, 4);
    lower.layer = 7;
    lower.tileOffset = 0x40;
    lower.map = scene->unk1228;
    lower.extendedSlot = 2;
    lower.useExtendedPalette = 1;
    lower.paletteOffset = 0;
    GraphicsLoad_Run(&lower);
    func_02006d70(lower.file);
    func_0201bafc(&lower);
    lower.file = func_02006d98(data_ov022_02267dbc, 4);
    lower.layer = 7;
    lower.tileOffset = 0x6040;
    lower.map = scene->unk2128;
    lower.extendedSlot = 2;
    lower.useExtendedPalette = 1;
    lower.paletteOffset = 0x400;
    GraphicsLoad_Run(&lower);
    func_02006d70(lower.file);
    func_0201bafc(&lower);
    lower.file = func_02006d98(data_ov022_02267dd8, 4);
    lower.layer = 7;
    lower.tileOffset = 0x7840;
    lower.map = scene->unk2228;
    lower.extendedSlot = 2;
    lower.useExtendedPalette = 1;
    lower.paletteOffset = 0x600;
    GraphicsLoad_Run(&lower);
    func_02006d70(lower.file);
    func_ov022_0226797c(0);
    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, (void *)0x5000400, 0x20);
    MIi_CpuCopyFast(data_02060934, (void *)0x5000420, 0x20);

    *(volatile u16 *)0x400100a = (*(volatile u16 *)0x400100a & ~3) | 3;
    *(volatile u32 *)0x4001014 = 0;
    *(volatile u16 *)0x400100a = (*(volatile u16 *)0x400100a & 0x43) | 0x208;
    MI_CpuClearFast(G2S_GetBG1ScrPtr(), 0x800);
    *(volatile u16 *)0x400100e = (*(volatile u16 *)0x400100e & ~3) | 3;
    *(volatile u32 *)0x400101c = 0xc00000;
    *(volatile u16 *)0x400100e = (*(volatile u16 *)0x400100e & 0x43) | 0x684;
    MI_CpuClearFast(G2S_GetBG3CharPtr(), 0x40);
    file = func_02006d98(data_ov022_02267d8c, 4);
    func_0201bafc(&background);
    background.file = file;
    background.layer = 8;
    background.tileOffset = 0x40;
    background.map = 0;
    background.paletteOffset = 0;
    background.extendedSlot = 3;
    background.useExtendedPalette = 1;
    GraphicsLoad_Run(&background);
    func_02006d70(file);
    planes = (*(volatile u32 *)0x4001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x4001000 = (*(volatile u32 *)0x4001000 & ~0x1f00) | ((planes | 0xe) << 8);
    func_ov022_0225f470(&scene->unk2b40, data_ov022_02267df4, 2, 0, 1);

    Text_InitArea(&data_02093df0, 16, 3);
    MI_CpuClearFast((char *)Vram_GetSubBg1TileBase() + 0x20, 0x600);
    Text_SetWidthModeForLanguage(data_02094d08[Wireless_IsParent()]);
    parent = Wireless_IsParent();
    Text_DrawWithOutline(&data_02093df0, data_02094d0a + parent * 24, (char *)Vram_GetSubBg1TileBase() + 0x20, 1, 6, 12);
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 0x27, 1, 0);
    Text_InitArea(&data_02093df0, 16, 3);
    MI_CpuClearFast((char *)Vram_GetSubBg1TileBase() + 0x620, 0x600);
    Text_SetWidthModeForLanguage(data_02096fa8.unk5cc_3);
    Text_DrawWithOutline(&data_02093df0, data_02097575, (char *)Vram_GetSubBg1TileBase() + 0x620, 1, 6, 12);
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 0x147, 0x31, 0);
    func_ov022_02267260(1);

    Ov022_LoadTradeCard(14, 0);
    for (player = 0; player < 2; player++) {
        for (i = 0; i < ((int *)scene + player)[0x471]; i++) {
            Ov022_LoadTradeCard(i + player * 7, scene->unk11cc[player][i]);
        }
    }
}
