#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"
#include "../game/sprite_cell.h"

extern int func_ov000_021c41d0(int arg0);
extern Sprite *func_02005fe8(int engine, int order);

void func_ov000_021c3ee0(void) {
    Ov000_0225dcc4 *state = &data_ov000_02272b04;
    int i;
    int x;
    int column;
    int cell;

    if (gSave.language == 0) {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i * 2] != 0
                && (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                Sprite sprite;

                sprite.attr01 = 9 | 0x40000000 | ((func_ov000_021c41d0(i) & 0x1ff) << 16);
                sprite.attr2 = i * 128 / 128;
                MIi_CpuCopy16(&sprite, func_02005fe8(2, 0), 6);
            } else {
                func_ov000_021c55b8(&state->unk4cc, 2, func_ov000_021c41d0(i) + 2, 11, 1, 0x17);
            }
        }
        if ((state->unk4c & 0x10) == 0) {
            return;
        }
        func_ov000_021c55b8(&state->unk4cc, 2, func_ov000_021c41d0(state->unk60) + 2, 0x16, 1, 9);
        return;
    }
    x = func_ov000_021c41d0(0);
    if (state->unk4c & 0x10) {
        func_ov000_021c55b8(&state->unk4cc, 2, func_ov000_021c41d0(state->unk60) + 2, 10, 0, 9);
    }
    for (column = 0; column < state->unk68; column++) {
        if (state->unkc8[column] != 0) {
            Sprite sprite;

            sprite.attr01 = 9 | 0x40000000 | ((x & 0x1ff) << 16);
            sprite.attr2 = column * 128 / 128;
            MIi_CpuCopy16(&sprite, func_02005fe8(2, 10), 6);
        }
        x += state->unk70[column];
    }
    for (cell = 0; cell < state->unk68 / 2; cell++) {
        func_ov000_021c55b8(&state->unk4cc, 2, func_ov000_021c41d0(0) + cell * 12, 12, 1, 0x17);
    }
}
