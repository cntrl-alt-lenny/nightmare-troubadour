#include "../game/ov020_board.h"
#include "../game/ov020_status.h"
#include <nitro/mi.h>
#include "../game/ov020_duel_info.h"
#include "../game/text.h"

extern TextState data_020924d0;
extern void *Vram_GetSubBg0TileBase(void);
extern unsigned short *G2S_GetBG0ScrPtr(void);

extern const char data_ov020_0227cb9c[];
extern int Ov020_GetPileCount(int player, int area);
extern char *DialogText_Get(int index);
extern int sprintf(char *dst, const char *fmt, ...);

void func_ov020_02269024(Ov020CardInfo *info, Ov020BoardLocation *location) {
    char countText[64];
    char text[256];
    int pile, count;
    int player, area, opposing;
    u16 shown;
    char *tiles;
    u16 *map;
    int tile, y, x;

    player = location->player;
    area = location->area;
    opposing = player == (gOv020_DuelInfo.localPlayer ^ 1);
    pile = opposing + (area - 12) * 2;
    count = Ov020_GetPileCount(player, area);
    shown = (u8)(pile + 10) | ((u8)count << 8);
    if (info->name == -shown) {
        return;
    }
    info->name = -shown;
    sprintf(countText, DialogText_Get(0x24e), count);
    sprintf(text, data_ov020_0227cb9c, DialogText_Get(pile + 0x246), countText);
    tiles = (char *)Vram_GetSubBg0TileBase() + 0x400;
    Text_InitArea(&data_020924d0, 64, 2);
    MI_CpuClearFast(tiles, 0x1000);
    Text_DrawWithOutline(&data_020924d0, text, tiles, 1, 3, 12);
    map = G2S_GetBG0ScrPtr() + 0x2c0;
    tile = 32;
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            *map++ = tile++;
        }
        tile += 32;
    }
    info->nameTiles = 0;
    info->scrollTicks = info->firstTile = 0;
}
