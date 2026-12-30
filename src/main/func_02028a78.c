#include "game/card_text.h"
#include "game/memory_clear.h"

extern TextState data_02093df0;
extern char *Card_GetName(int id);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_02028a78(void) {
    u16 map[2][32];
    char *base;
    int left;
    int y;
    int x;

    base = (char *)Layer_GetTiles(gCardText.unk5c) + 0x220;
    MI_CpuClearFast(Layer_GetMap(gCardText.unk5c), sizeof(map));
    MI_CpuClearFast(base, 0x1000);
    Text_InitArea(&data_02093df0, 64, 2);
    Text_DrawWithOutline(&data_02093df0, Card_GetName(gCardText.unk04), base, 1, 2, 12);
    left = 0;
    gCardText.nameWidth = (data_02093df0.x + 6) & ~7;
    if (gCardText.nameWidth <= gCardText.unk0c) {
        left = (gCardText.unk0c - gCardText.nameWidth) / 8 / 2;
    }
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            u16 tile;

            if (x < left) {
                tile = 0;
            } else {
                tile = 0x9011 + y * 64 + (x - left);
            }
            map[y][x] = tile;
        }
    }
    MIi_CpuCopyFast(map, Layer_GetMap(gCardText.unk5c), sizeof(map));
    gCardText.scroll = 0;
}
