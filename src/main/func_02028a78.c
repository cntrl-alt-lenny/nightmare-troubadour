#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    int y;
} TextState;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0xc];
    int unk30;
    char pad34[0x18];
    char *unk4C;
    char pad50[0x8];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern CardText gCardText;
extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern TextState data_02093df0;
extern char *Card_GetName(int id);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_02028a78(void) {
    u16 map[2][32];
    char *base;
    int left;
    int y;
    int x;

    base = (char *)Layer_GetTiles(gCardText.unk5C) + 0x220;
    MI_CpuClearFast(Layer_GetMap(gCardText.unk5C), sizeof(map));
    MI_CpuClearFast(base, 0x1000);
    Text_InitArea(&data_02093df0, 64, 2);
    Text_DrawWithOutline(&data_02093df0, Card_GetName(gCardText.unk4), base, 1, 2, 12);
    left = 0;
    gCardText.unk8 = (data_02093df0.x + 6) & ~7;
    if (gCardText.unk8 <= gCardText.unkC) {
        left = (gCardText.unkC - gCardText.unk8) / 8 / 2;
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
    MIi_CpuCopyFast(map, Layer_GetMap(gCardText.unk5C), sizeof(map));
    gCardText.unk10 = 0;
}
