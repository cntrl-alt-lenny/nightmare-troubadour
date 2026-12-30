#include "../game/main_shared.h"
#include <nitro/io.h>
#include "../game/shared_scene.h"
#include <nitro/shared_work.h>
#include "game/types.h"

#define KEY_MASK 0x2fff

void func_02005c14(void) {
    SharedState *state = &gSharedState;
    u16 current;
    u16 previous;

    data_02093340.unk40 = data_02093340.unk42;
    data_02093340.unk42 = ((REG_KEYS | KEYS_FROM_ARM7) ^ KEY_MASK) & KEY_MASK;
    current = data_02093340.unk42;
    previous = data_02093340.unk40;
    data_02093340.unk44 = current & (current ^ previous);
    data_02093340.unk46 = data_02093340.unk44;
    if (current != previous) {
        state->keys.unk48 = 0;
        return;
    }
    state->keys.unk48++;
    if (state->keys.unk48 > 20) {
        state->keys.unk48 -= 6;
        state->keys.unk46 |= state->keys.unk42;
    }
}
