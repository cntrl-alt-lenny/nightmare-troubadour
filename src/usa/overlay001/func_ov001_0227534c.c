#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/named_deck.h"
#include "../game/shared_scene.h"
#include "../game/ov001_shared.h"
#include "../game/scene2d.h"

typedef struct TextState TextState;

extern TextState data_02092530;
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern char *GameText_Get(int id);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *strcpy(char *dst, const char *src);

extern char data_02093494[];
extern u16 data_0205fc48[];

extern int func_ov001_02278fe8(void);
extern int Recipe_Save(int group, int slot, const NamedDeck *recipe);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern u32 func_020064b8(void);

int func_ov001_0227534c(void) {
    Ov001_022631e8 *work = &data_ov001_0227a048;
    Ov001DeckSlot *entry;
    int group = data_ov001_02284048.unk370;
    int slot = data_ov001_02285048.unke84;

    entry = &data_ov001_0227a1c4[group - 1][slot];
    switch (gSharedState.part) {
    case 0:
        gSharedState.result = 0;
        func_ov001_02278fe8();
        entry->recipe.language = gSharedState.deckNameLanguages[1];
        strcpy(entry->recipe.name, data_02093494);
        work->unka370 = group;
        work->unkbe84 = slot;
        if (!Recipe_Save(work->unka370 - 1, work->unkbe84, &entry->recipe)) {
            u16 palette[16];
            char *tiles;
            u16 *map;

            GXS_LoadBGPltt(data_0205fc48, 0, 0x20);
            Palette_MakeGradient(palette, 0x24e6, 0x6b5b);
            MIi_CpuCopyFast(palette, DB_BG_PALETTE(15), sizeof(palette));
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x418;
            MI_CpuClearFast(Layer_GetMap(7), 0x800);
            MI_CpuClearFast(Layer_GetTiles(7), 0xd20);
            tiles = (char *)Layer_GetTiles(7) + 0x20;
            map = Layer_GetMap(7) + 0x83;
            Text_InitArea(&data_02092530, 0x1a, 4);
            Text_SetSpacing(&data_02092530, 0, 0xe);
            Text_Draw(&data_02092530, GameText_Get(0x168), tiles, 1, 1, 0xc);
            Text_WriteMap(&data_02092530, map, 1, 0);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x400;
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3b, -16);
            gSharedState.part++;
        } else {
            gSharedState.step = 0;
            return 1;
        }
        break;
    case 1:
        if (func_020064b8() || (data_020933a0.unk42 & 1)) {
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1300;
            gSharedState.step = 0;
            return 1;
        }
        break;
    }
    return 0;
}
