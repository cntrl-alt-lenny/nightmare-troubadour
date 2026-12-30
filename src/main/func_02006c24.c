#include "game/memory.h"
#include "game/scene.h"

extern void func_02007110(void);

void func_02006c24(void) {
    MemoryState *state = &data_02094f64;

    if (!state->pending) {
        return;
    }
    func_02007110();
    if (state->start != 0) {
        Scene_SetFunction(state->start);
    }
    state->pending = 0;
    state->start = 0;
}
