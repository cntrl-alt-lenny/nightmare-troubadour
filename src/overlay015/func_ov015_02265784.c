#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TextState TextState;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    u8 pad0[0x68];
    u32 unk68;
} UnkStruct;

extern u8 data_ov015_0226b9e8[];
extern Struct_02096fa8 data_02096fa8;
extern UnkStruct data_ov015_0226b9c4;
extern void *Layer_GetTiles(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

void func_ov015_02265784(const char *string) {
    char *tiles;
    TextState *text = (TextState *)data_ov015_0226b9e8;

    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(9) + 0x1000, 0x800);
    Text_InitArea(text, 0x20, 2);
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    Text_Draw(text, string, tiles, 1, 1, 12);
    data_ov015_0226b9c4.unk68 |= 0x100;
}
