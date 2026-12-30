#include "../game/memory.h"
#include "../game/scene.h"

void func_02006b98(int overlay, int secondOverlay, SceneStep start) {
    MemoryState *state = &data_020936a4;

    state->unk00 = overlay;
    state->unk04 = secondOverlay;
    state->pending = 1;
    state->start = start;
}
