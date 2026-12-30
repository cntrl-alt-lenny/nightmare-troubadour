#include "game/scene2d.h"
#include "game/memory_clear.h"

typedef struct {
    int name;
    char pad4[0xc];
    int nameTiles;
    int scrollTicks;
    int firstTile;
    int availableTiles;
} Ov020CardInfo;

extern TextState data_02093df0;
extern void *Vram_GetSubBg0TileBase(void);
extern char *Card_GetName(int id);
extern unsigned short *G2S_GetBG0ScrPtr(void);

void func_ov020_0226b7a0(Ov020CardInfo *info, int name) {
    int offset, maxTile, firstTile;

    if (name && name != info->name) {
        char *base;
        u16 *dest;
        int tile, y, x;

        info->name = name;
        base = (char *)Vram_GetSubBg0TileBase() + 0x400;
        Text_InitArea(&data_02093df0, 64, 2);
        MI_CpuClearFast(base, 0x1000);
        Text_DrawWithOutline(&data_02093df0, Card_GetName(name), base, 1, 3, 12);
        dest = G2S_GetBG0ScrPtr() + 22 * 32;
        tile = 32;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 32; x++) {
                *dest++ = tile++;
            }
            tile += 32;
        }
        info->nameTiles = (u32)(data_02093df0.x + 7) / 8;
        info->firstTile = 0;
        info->scrollTicks = info->firstTile;
    } else if (name) {
        u16 *dest;
        int tile, y, x;

        info->scrollTicks = (info->scrollTicks + 1) % (info->nameTiles * 8 + 96);
        offset = info->scrollTicks / 8 - info->availableTiles;
        maxTile = info->nameTiles - info->availableTiles;
        firstTile = offset > maxTile ? maxTile : offset;
        firstTile = firstTile <= 0 ? 0 : firstTile;
        if (info->firstTile == firstTile) {
            return;
        }
        info->firstTile = firstTile;
        dest = G2S_GetBG0ScrPtr() + 22 * 32;
        tile = firstTile + 32;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 32; x++) {
                *dest++ = tile++;
            }
            tile += 32;
        }
    } else {
        info->name = 0;
        MI_CpuClearFast(G2S_GetBG0ScrPtr() + 22 * 32, 0x80);
    }
}
