#include "game/memory_clear.h"
#include "game/save.h"
#include "game/ov022_shared.h"

typedef struct CellAnimation CellAnimation;
typedef struct TextState TextState;

extern Ov022_02267e44Part9C data_ov022_02267ee0[];
extern TextState data_02093df0;

extern int memcmp(const void *left, const void *right, unsigned int count);
extern void *Vram_GetSubBg1TileBase(void);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern u16 *G2S_GetBG2ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int func_02000d5c(const char *text, int size);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov022_02260474(int index) {
    int style;
    u16 *map;
    Ov022_02267e44 *scene = &data_ov022_02267e44;

    int slot = index % 4;
    Ov022_02267e44Part9C *row = &data_ov022_02267ee0[slot];
    int frame;
    char *tiles;
    u16 *labelMap;
    int x;

    if (row->unk0 != 0) {
        Ov022_02267e44Part9C *drawn = &scene->unk13c[slot];
        if (memcmp(drawn, row, sizeof(Ov022_02267e44Part9C)) != 0) {
            tiles = (char *)Vram_GetSubBg1TileBase() + 0x2020 + slot * 0x6c0;
            map = G2S_GetBG1ScrPtr() + 0x81 + slot * 0x100;
            MI_CpuClearFast(tiles, 0x6c0);
            Text_InitArea(&data_02093df0, 27, 2);
            if (row->unk0 >= 4000) {
                Text_SetWidthModeForLanguage(row->languages.unk0);
                Text_DrawWithOutline(&data_02093df0, row->names.unk0, tiles, 6, 2, 12);
                Text_WriteMap(&data_02093df0, map, slot * 0x36 + 0x101, 0);
            } else {
                Text_SetWidthModeForLanguage(row->languages.unk0);
                x = (0x60 - func_02000d5c(row->names.unk0, 12)) / 2;
                Text_DrawWithOutline(&data_02093df0, row->names.unk0, tiles, (x > 0 ? x : 0) + 6, 2, 12);
                Text_SetWidthModeForLanguage(row->languages.unk1);
                x = (0x60 - func_02000d5c(row->names.unk11, 12)) / 2;
                Text_DrawWithOutline(&data_02093df0, row->names.unk11, tiles, (x > 0 ? x : 0) + 0x75, 2, 12);
                Text_WriteMap(&data_02093df0, map, slot * 0x36 + 0x101, 0);
            }
        }
        Text_SetWidthModeForLanguage(gSave.language);
        frame = row->unk0 - 1;
        if (row->unk0 == 5) {
            frame = 0;
        }
        if (row->unk0 >= 4000) {
            frame = 4;
        }
        if (row->unk0 != drawn->unk0 || (scene->unk8c == slot) != (scene->unk90 == slot)) {
            if (row->unk0 > 1 || scene->unk8c == slot) {
                style = 1;
            } else {
                style = 0;
            }
            if (row->unk0 == 4) {
                style = 2;
            }
            if (row->unk0 == 5) {
                style = 3;
            }
            if (row->unk0 >= 4000) {
                map = G2S_GetBG2ScrPtr() + slot * 0x100;
                MIi_CpuCopyFast(scene->rows1928[scene->unk8c == slot], map, 0x1c0);
            } else {
                map = G2S_GetBG2ScrPtr() + slot * 0x100;
                MIi_CpuCopyFast(scene->rows1228[style], map, 0x1c0);
            }
            labelMap = G2S_GetBG1ScrPtr() + 0x26 + slot * 0x100;
            Text_InitArea(&data_02093df0, 21, 2);
            Text_WriteMap(&data_02093df0, labelMap, frame * 0x2a + 1, 0);
        }
        if (row->unk0 < 4000) {
            func_ov022_0225f370(&scene->unk2B40, 2, scene->unk70 + 0x78 - scene->unk98,
                                index * 64 + 0x23 - scene->unk88, 3, 6 - (row->unk0 == 2));
            func_ov022_0225f370(&scene->unk2B40, 2, scene->unk70 + 0x18 - scene->unk98,
                                index * 64 + 0xc - scene->unk88, 2, frame + 1);
        } else {

            func_ov022_0225f370(&scene->unk2B40, 2, scene->unk70 + 0x18 - scene->unk98,
                                index * 64 + 0xc - scene->unk88, 2, 7);
        }
        if (scene->unk70 == 0 && scene->unk50 == 0 && index == scene->unk74) {
            func_ov022_0225f3e4(&scene->unk2B40, 2, 9 - scene->unk98, index * 64 - scene->unk88, 2, 0x2b);
            func_ov022_0225f3e4(&scene->unk2B40, 2, 9 - scene->unk98, index * 64 + 0x27 - scene->unk88, 2, 0x2c);
            func_ov022_0225f3e4(&scene->unk2B40, 2, 0xdf - scene->unk98, index * 64 - scene->unk88, 2, 0x2d);
            func_ov022_0225f3e4(&scene->unk2B40, 2, 0xdf - scene->unk98, index * 64 + 0x27 - scene->unk88, 2, 0x2e);
        }
        drawn->unk0 = row->unk0;
        scene->unk13c[slot].languages = row->languages;
        scene->unk13c[slot].names = row->names;
    } else {
        if (scene->unk13c[slot].unk0 == 0) {
            return;
        }
        scene->unk13c[slot].unk0 = 0;
        MI_CpuClearFast(G2S_GetBG2ScrPtr() + slot * 0x100, 0x200);
        MI_CpuClearFast(G2S_GetBG1ScrPtr() + slot * 0x100, 0x200);
    }
}
