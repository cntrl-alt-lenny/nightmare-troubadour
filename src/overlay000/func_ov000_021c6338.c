#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"

typedef struct {
    u32 attr;
    u16 tile;
} SpriteView;

extern Main_02096fa8 data_02096fa8;
extern Ov000_0225dcc4 data_ov000_0225dcc4;

extern int func_ov000_021c6628(int arg0);
extern void *func_020060f0(int arg0, int arg1);
extern void func_ov000_021c7a10(Ov000_021c7a10 *arg0, void *arg1, int x, int y, int arg4, int frame);

void func_ov000_021c6338(void) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int i;
    int x;
    int column;
    int cell;

    if (data_02096fa8.language == 0) {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i * 2] != 0
                && (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                SpriteView sprite;

                sprite.attr = 9 | 0x40000000 | ((func_ov000_021c6628(i) & 0x1ff) << 16);
                sprite.tile = i * 128 / 128;
                MIi_CpuCopy16(&sprite, func_020060f0(2, 0), 6);
            } else {
                func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(i) + 2, 11, 1, 0x17);
            }
        }
        if ((state->unk4c & 0x10) == 0) {
            return;
        }
        func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(state->unk60) + 2, 0x16, 1, 9);
        return;
    }
    x = func_ov000_021c6628(0);
    if (state->unk4c & 0x10) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(state->unk60) + 2, 10, 0, 9);
    }
    for (column = 0; column < state->unk68; column++) {
        if (state->unkc8[column] != 0) {
            SpriteView sprite;

            sprite.attr = 9 | 0x40000000 | ((x & 0x1ff) << 16);
            sprite.tile = column * 128 / 128;
            MIi_CpuCopy16(&sprite, func_020060f0(2, 10), 6);
        }
        x += state->unk70[column];
    }
    for (cell = 0; cell < state->unk68 / 2; cell++) {
        func_ov000_021c7a10(&state->unk4cc, (void *)2, func_ov000_021c6628(0) + cell * 12, 12, 1, 0x17);
    }
}
