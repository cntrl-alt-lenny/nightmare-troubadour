#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

typedef struct {
    char pad0[0x24];
    int unk24;
} UnkStruct;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;
extern TextState data_02093df0;
extern unsigned char data_ov005_021c0800[];
extern unsigned char data_ov005_021c0804[];
extern int G2_GetBG3CharPtr(void);
extern int G2_GetBG3ScrPtr(void);
extern char *GameText_Get(int id);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern unsigned char *strcat(unsigned char *dst, const unsigned char *src);
extern int func_02000d5c(const char *string, int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov005_021bf8ac(UnkStruct *self) {
    char string[0x40];
    int x;

    char *tiles = (char *)G2_GetBG3CharPtr() + 0x1220;
    MI_CpuClearFast(tiles, 0x800);
    OS_SPrintf(string, GameText_Get(0x1c3), self->unk24);
    if (self->unk24 >= 100) {
        strcat((unsigned char *)string, data_02096fa8.unk4_0 == 0 ? data_ov005_021c0800 : data_ov005_021c0804);
    }
    x = 0xf8 - func_02000d5c(string, 12);
    if (x < 0) {
        x = 0;
    }
    Text_InitArea(&data_02093df0, 32, 2);
    Text_Draw(&data_02093df0, string, tiles, x, 2, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG3ScrPtr() + 0x2c0, 0x91, 2);
    return 1;
}
