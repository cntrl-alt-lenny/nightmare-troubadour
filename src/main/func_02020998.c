#include "game/memory_clear.h"
#include "game/script_state.h"

int func_02020998(void) {
    ScriptShared *shared;
    int i;

    MI_CpuClear32(shared = &gScriptShared, sizeof(gScriptShared));
    for (i = 0; i < 0x100; i++) {
        shared->items[i].id = -1;
    }
    return 1;
}
