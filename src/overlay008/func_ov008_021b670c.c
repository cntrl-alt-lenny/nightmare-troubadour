#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct TextState TextState;

typedef struct {
    char pad0[0xb84];
    int unkb84;
    char padb88[0x14];
    int unkb9c;
} Struct_02094160;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
} Unk021b6e30;

#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)

extern char data_ov008_021b6f14[];
extern Struct_02094160 gSharedState;
extern Unk021b6e30 data_ov008_021b6e30[];
extern TextState data_02093df0;

extern void *Vram_GetSubBg0TileBase(void);
extern int func_02018ce0(void);
extern char *GameText_Get(int id);
extern int func_020590c8(const unsigned char *s);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov008_021b670c(void) {
    char *string;
    char *tiles;
    Unk021b6e30 *entry;
    int index;
    int id;
    int unkb9c;
    int unkb84;
    int i;
    char *p;
    int width;
    int maxWidth;
    int length;
    int y;
    int x;

    MI_CpuClearFast(tiles = (char *)Vram_GetSubBg0TileBase() + 0x40, 0x1600);
    string = data_ov008_021b6f14;
    index = 0;
    id = func_02018ce0();
    unkb9c = gSharedState.unkb9c;
    unkb84 = gSharedState.unkb84;
    for (i = 0; i < 19; i++) {
        int a = data_ov008_021b6e30[i].unk0;
        if (a != id)
            continue;
        a = data_ov008_021b6e30[i].unk2;
        if (a != unkb9c)
            continue;
        if (data_ov008_021b6e30[i].unk4 == 1) {
            a = data_ov008_021b6e30[i].unk6;
            if (a != unkb84)
                continue;
        }
        index = i;
        break;
    }
    entry = &data_ov008_021b6e30[index];
    if (entry->unk8 >= 0) {
        string = GameText_Get(entry->unk8 + 0x353);
    }
    width = 0;
    maxWidth = 0;
    for (p = string; *p; p++) {
        if (*p == '\n') {
            width = 0;
        } else {
            width += 6;
            if (width > maxWidth)
                maxWidth = width;
        }
    }
    length = (u32)func_020590c8((const unsigned char *)string) * 12 / 2;
    if (length > 176)
        y = -84;
    else
        y = -90;
    if (maxWidth >= 176)
        x = -40;
    else
        x = -((176 - maxWidth) / 2 + 40);
    REG_DB_BG0OFS = (x & 0x1ff) | (((u32)y << 16) & 0x1ff0000);
    Text_InitArea(&data_02093df0, 0x16, 8);
    Text_SetSpacing(&data_02093df0, 0, 0);
    Text_SetSpaceWidth(&data_02093df0, 5);
    Text_Draw(&data_02093df0, string, tiles, 0, 0, 12);
    Text_SetSpaceWidth(&data_02093df0, -1);
    return 1;
}
