#include "game/main_shared.h"
#include "game/ov000_shared.h"

typedef struct {
    u32 attr;
    u16 tile;
} SpriteView;

extern Main_02096fa8 data_02096fa8;
extern Ov000_0225dcc4 data_ov000_0225dcc4;

extern void *func_020060f0(int arg0, int arg1);

void func_ov000_021c4ae4(void) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    SpriteView sprite;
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
            if (data_02096fa8.language == 0) {
                palette = (state->unk5c == 0 && index < 0x36 ? 1 : 0) + 1;
            }
            sprite.attr = ((row * 16 + 0x28) & 0xff) | 0x40000000 | (((column * 16 + 0x31) & 0x1ff) << 16);
            sprite.tile = (tile * 128 / 128) | (palette << 12);
            MIi_CpuCopy16(&sprite, func_020060f0(2, 0), 6);
        }
    }
}
