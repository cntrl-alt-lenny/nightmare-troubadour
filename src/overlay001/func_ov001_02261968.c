#include "game/main_shared.h"
#include "game/ov001_shared.h"
#include "game/scene2d.h"

extern Ov001_022631e8 data_ov001_022631e8;
extern Main_02096fa8 data_02096fa8;

void func_ov001_02261968(int flags, int first, int selected, int arg3) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    char *tiles;
    TextState *text;
    int count;
    int i;
    Ov001_02261968_2 *entry;

    if (!(flags & 8)) {
        return;
    }
    count = work->unkbe98 >= 6 ? 6 : work->unkbe98;
    text = &work->unkbe4c;
    tiles = (char *)Vram_GetSubBg1TileBase() + 0x820;
    for (i = 0; i < count; i++) {
        if ((work->unk19c + work->unka370 - 1)->unk0[first + i].unk0 != -1) {
            entry = &work->unk19c[work->unka370 - 1].unk0[first + i].unk4;
            Text_SetWidthModeForLanguage(entry->language);
            Text_Draw(text, entry->string, tiles, 1, i * 0x14 + 1, 0xc);
        }
    }
    Text_SetWidthModeForLanguage(data_02096fa8.language);
}
