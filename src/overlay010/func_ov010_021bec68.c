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
    int unk0;
    u32 version : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct {
    char pad0[0x20];
    int perMille;
    int owned;
    int isAllCards;
} PackInfo;

extern Struct_02096fa8 data_02096fa8;
extern TextState data_02093df0;
extern unsigned char data_ov010_021bfbb8[];
extern unsigned char data_ov010_021bfbbc[];

extern char *G2_GetBG3CharPtr(void);
extern int G2_GetBG3ScrPtr(void);
extern char *GameText_Get(int id);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern unsigned char *strcat(unsigned char *dst, const unsigned char *src);
extern int func_02000d5c(const char *string, int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov010_021bec68(PackInfo *info) {
    char text[64];
    char *tiles = G2_GetBG3CharPtr() + 0x1220;
    int x;

    MI_CpuClearFast(tiles, 0x800);
    if (info->isAllCards) {
        int percent;
        int perMille;

        perMille = info->perMille;
        percent = perMille / 10;
        if (percent >= 50) {
            OS_SPrintf(text, GameText_Get(0x1d0), info->owned, percent % 1000, perMille % 10);
            if (info->perMille / 10 >= 100) {
                strcat((unsigned char *)text, data_02096fa8.version == 0 ? data_ov010_021bfbb8 : data_ov010_021bfbbc);
            }
        } else {
            OS_SPrintf(text, GameText_Get(0x1cf), info->owned);
        }
    } else {
        OS_SPrintf(text, GameText_Get(0x1ce), info->perMille / 10 % 1000);
        if (info->perMille / 10 >= 100) {
            strcat((unsigned char *)text, data_02096fa8.version == 0 ? data_ov010_021bfbb8 : data_ov010_021bfbbc);
        }
    }
    x = 248 - func_02000d5c(text, 12);
    if (x < 0) {
        x = 0;
    }
    Text_InitArea(&data_02093df0, 32, 2);
    Text_Draw(&data_02093df0, text, tiles, x, 2, 12);
    Text_WriteMap(&data_02093df0, (u16 *)(G2_GetBG3ScrPtr() + 0x580), 0x91, 2);
    return 1;
}
