#include "game/memory_clear.h"
#include "game/ov015_shared.h"
#include "game/save.h"

extern u8 data_ov015_0226b9e8[];
extern void *Layer_GetTiles(int layer);

void func_ov015_02265784(const char *string) {
    char *tiles;
    TextState *text = (TextState *)data_ov015_0226b9e8;

    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(9) + 0x1000, 0x800);
    Text_InitArea(text, 0x20, 2);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_Draw(text, string, tiles, 1, 1, 12);
    data_ov015_0226b9c4.unk68 |= 0x100;
}
