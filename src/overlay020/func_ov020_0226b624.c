#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    int y;
} TextState;

typedef struct {
    int name;
    int unk4;
    int unk8;
    int unkC;
    int nameTiles;
    int scrollTicks;
    int firstTile;
    int availableTiles;
} Ov020CardInfo;

extern TextState data_02093df0;
extern void *Vram_GetSubBg0TileBase(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern unsigned short *G2S_GetBG0ScrPtr(void);

typedef unsigned char u8;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;
extern const char data_ov020_0227f1ec[];
extern int Ov020_GetPileCount(int player, int area);
extern char *DialogText_Get(int index);
extern int sprintf(char *dst, const char *fmt, ...);

void func_ov020_0226b624(Ov020CardInfo *info, Ov020BoardLocation *location) {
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
    sprintf(text, data_ov020_0227f1ec, DialogText_Get(pile + 0x246), countText);
    tiles = (char *)Vram_GetSubBg0TileBase() + 0x400;
    Text_InitArea(&data_02093df0, 64, 2);
    MI_CpuClearFast(tiles, 0x1000);
    Text_DrawWithOutline(&data_02093df0, text, tiles, 1, 3, 12);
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
