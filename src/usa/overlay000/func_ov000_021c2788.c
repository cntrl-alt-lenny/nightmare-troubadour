#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"
#include "../game/sprite_cell.h"

extern Sprite *func_02006018(int engine, int order);

void func_ov000_021c2788(void) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;
    Sprite sprite;
    int row;
    int column;
    int index;
    int tile;
    int palette;

    for (row = 0; row < 7; row++) {
        for (column = 0; column < 11; column++) {
            index = (row + state->unk64) * 11 + column;
            tile = index % 77 + 0x14;
            palette = 1;
            if (gSave.language == 0) {
                palette = (state->unk5c == 0 && index < 0x36 ? 1 : 0) + 1;
            }
            sprite.attr01 = ((row * 16 + 0x28) & 0xff) | 0x40000000 | (((column * 16 + 0x31) & 0x1ff) << 16);
            sprite.attr2 = (tile * 128 / 128) | (palette << 12);
            MIi_CpuCopy16(&sprite, func_02006018(2, 0), 6);
        }
    }
}
