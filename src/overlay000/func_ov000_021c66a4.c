#include "game/main_shared.h"
#include "game/ov000_shared.h"

extern Main_02096fa8 data_02096fa8;
extern Ov000_0225dcc4 data_ov000_0225dcc4;

extern void func_ov000_021c6e18(void);

int func_ov000_021c66a4(void) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int first;
    int last;
    int i;

    if (data_02096fa8.language == 0) {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i * 2] != 0 &&
                (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                break;
            }
        }
        first = i;
        for (i = state->unk68 - 1; i >= 0; i--) {
            if (state->unkc8[i * 2] != 0 &&
                (u16)((u8)state->unkc8[i * 2 + 1] | ((u8)state->unkc8[i * 2] << 8)) != 0x8140) {
                break;
            }
        }
        last = i;
        if (first <= last) {
            for (i = first; i <= last; i++) {
                if (state->unkc8[i * 2] == 0) {
                    state->unkc8[i * 2] = 0x81;
                    state->unkc8[i * 2 + 1] = 0x40;
                }
            }
            for (i = 0; i < state->unk68; i++) {
                if (i < last + 1 - first) {
                    state->unkc8[i * 2] = state->unkc8[(i + first) * 2];
                    state->unkc8[i * 2 + 1] = state->unkc8[(i + first) * 2 + 1];
                } else {
                    state->unkc8[i * 2] = 0;
                    state->unkc8[i * 2 + 1] = 0;
                }
            }
            func_ov000_021c6e18();
            return 1;
        }
    } else {
        for (i = 0; i < state->unk68; i++) {
            if (state->unkc8[i] != 0 && state->unkc8[i] != ' ') {
                break;
            }
        }
        first = i;
        for (i = state->unk68 - 1; i >= 0; i--) {
            if (state->unkc8[i] != 0 && state->unkc8[i] != ' ') {
                break;
            }
        }
        last = i;
        if (first <= last) {
            for (i = 0; i < state->unk68; i++) {
                if (i < last + 1 - first) {
                    state->unkc8[i] = state->unkc8[i + first];
                } else {
                    state->unkc8[i] = 0;
                }
            }
            func_ov000_021c6e18();
            return 1;
        }
    }
    return 0;
}
