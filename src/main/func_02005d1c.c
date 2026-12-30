#include <nitro/io.h>
#include "game/shared_scene.h"
#include <nitro/shared_work.h>
#include "game/types.h"

typedef struct {
    char pad0[0x40];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern Unk02094c60 data_02094c60;

#define KEY_MASK 0x2fff

void func_02005d1c(void) {
    SharedState *state = &gSharedState;
    u16 current;
    u16 previous;

    data_02094c60.unk40 = data_02094c60.unk42;
    data_02094c60.unk42 = ((REG_KEYS | KEYS_FROM_ARM7) ^ KEY_MASK) & KEY_MASK;
    current = data_02094c60.unk42;
    previous = data_02094c60.unk40;
    data_02094c60.unk44 = current & (current ^ previous);
    data_02094c60.unk46 = data_02094c60.unk44;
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
