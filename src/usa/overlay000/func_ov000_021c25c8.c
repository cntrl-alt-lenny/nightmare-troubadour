#include "../game/ov000_shared.h"

void func_ov000_021c25c8(void) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;
    int x = state->unk54 % 11 * 16 + 0x31;
    int y = state->unk54 / 11 * 16 + 0x28;
    int width = 15;
    int height = 15;
    int offset;
    int left;
    int top;
    int right;
    int bottom;

    if (state->unk5c != 3) {
        switch (state->unk54) {
        case 0:
        case 11:
        case 22:
            x = 0x22;
            width = 0x1c;
            height = 0xf;
            break;
        case 33:
        case 55:
            x = 0x22;
            width = 0x1c;
            height = 0x1f;
            break;
        }
    }
    offset = (state->unk4c >> 4) & 1;
    top = y - 3 + offset;
    left = x - 3 + offset;
    func_ov000_021c56b4(&state->unk4cc, 2, left, top, 1, 12);
    bottom = y + height - 5 - offset;
    func_ov000_021c56b4(&state->unk4cc, 2, left, bottom, 1, 13);
    right = x + width - 5 - offset;
    func_ov000_021c56b4(&state->unk4cc, 2, right, top, 1, 14);
    func_ov000_021c56b4(&state->unk4cc, 2, right, bottom, 1, 15);
}
