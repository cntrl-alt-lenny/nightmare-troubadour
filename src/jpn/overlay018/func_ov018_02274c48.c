#include "../game/ov018_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_ov018_02274cc4(u32 id);
extern void func_ov018_02274d08(u32 id);

void func_ov018_02274c48(void)
{
    Ov018_022602c0 *state = &data_ov018_022750c0;
    int count;

    if (!state->unk2c8_8) {
        return;
    }
    count = state->unk2c8_0;
    if (count == 0) {
        func_ov018_02274d08(state->unk2cc);
    } else if (count == 0x40) {
        func_ov018_02274cc4(state->unk2c8_9);
    }
    state->unk2c8_0 = (count + 1) % 128;
}
