#include "../game/memory.h"
#include "../game/scene.h"

extern void func_02007004(void);

void func_02006b18(void) {
    MemoryState *state = &data_02093644;

    if (!state->pending) {
        return;
    }
    func_02007004();
    if (state->start != 0) {
        Scene_SetFunction(state->start);
    }
    state->pending = 0;
    state->start = 0;
}
