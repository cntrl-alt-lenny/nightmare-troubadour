#include "game/memory_clear.h"
#include "game/named_deck.h"

typedef struct TextState TextState;

extern TextState data_02093df0;
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern char *GameText_Get(int id);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *strcpy(char *dst, const char *src);

typedef struct {
    u8 language;
    char name[25];
    char pad1a[0xe6];
} NamedDeckView;

typedef struct {
    int unk0;
    NamedDeckView unk4;
} UnkEntry;

typedef struct {
    char pad0[0xa370];
    int unka370;
    char pada374[0x1b10];
    int unkbe84;
} UnkOv001;

typedef struct {
    char pad0[0x370];
    int unk370;
    char pad374[0xb10];
    int unke84;
} UnkOv001Sub;

typedef struct {
    char pad0[0x30];
    int unk30;
    char pad34[0xb20];
    int unkb54;
    int unkb58;
    char padb5c[0x7f];
    char unkbdb;
} Struct_02094160;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

#define REG_DB_DISPCNT (*(volatile u32 *)0x4001000)
#define REG_DB_BG2CNT (*(volatile u16 *)0x400100c)
#define REG_DB_BLDCNT ((volatile u16 *)0x4001050)

extern UnkOv001Sub data_ov001_0226d1e8;
extern UnkOv001Sub data_ov001_0226e1e8;
extern UnkEntry data_ov001_02263384[][30];
extern UnkOv001 data_ov001_022631e8;
extern Struct_02094160 gSharedState;
extern char data_02094d54[];
extern u16 data_02060934[];
extern Unk02094c60 data_02094c60;

extern int func_ov001_022620dc(void);
extern int Recipe_Save(int group, int slot, const NamedDeck *recipe);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern u32 func_02006590(void);

int func_ov001_0225e32c(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    UnkEntry *entry;
    int group = data_ov001_0226d1e8.unk370;
    int slot = data_ov001_0226e1e8.unke84;

    entry = &data_ov001_02263384[group - 1][slot];
    switch (gSharedState.unkb58) {
    case 0:
        gSharedState.unk30 = 0;
        func_ov001_022620dc();
        entry->unk4.language = gSharedState.unkbdb;
        strcpy(entry->unk4.name, data_02094d54);
        work->unka370 = group;
        work->unkbe84 = slot;
        if (!Recipe_Save(work->unka370 - 1, work->unkbe84, (const NamedDeck *)&entry->unk4)) {
            u16 palette[16];
            char *tiles;
            u16 *map;

            GXS_LoadBGPltt(data_02060934, 0, 0x20);
            Palette_MakeGradient(palette, 0x24e6, 0x6b5b);
            MIi_CpuCopyFast(palette, (void *)0x50005e0, sizeof(palette));
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x418;
            MI_CpuClearFast(Layer_GetMap(7), 0x800);
            MI_CpuClearFast(Layer_GetTiles(7), 0xd20);
            tiles = (char *)Layer_GetTiles(7) + 0x20;
            map = Layer_GetMap(7) + 0x83;
            Text_InitArea(&data_02093df0, 0x1a, 4);
            Text_SetSpacing(&data_02093df0, 0, 0xe);
            Text_Draw(&data_02093df0, GameText_Get(0x168), tiles, 1, 1, 0xc);
            Text_WriteMap(&data_02093df0, map, 1, 0);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x400;
            G2x_SetPlaneBrightness(REG_DB_BLDCNT, 0x3b, -16);
            gSharedState.unkb58++;
        } else {
            gSharedState.unkb54 = 0;
            return 1;
        }
        break;
    case 1:
        if (func_02006590() || (data_02094c60.unk42 & 1)) {
            G2x_SetPlaneBrightness(REG_DB_BLDCNT, 0x3f, -16);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1300;
            gSharedState.unkb54 = 0;
            return 1;
        }
        break;
    }
    return 0;
}
