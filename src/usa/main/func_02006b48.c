#include "../game/memory.h"
#include "../game/scene.h"

extern void func_02007034(void);

void func_02006b48(void) {
    MemoryState *state = &data_020936a4;

    if (!state->pending) {
        return;
    }
    func_02007034();
    if (state->start != 0) {
        Scene_SetFunction(state->start);
    }
    state->pending = 0;
    state->start = 0;
}
