#include "../game/script_state.h"

int func_0201fd14(int slot, int *src, int count) {
    int i;
    ScriptShared *shared = &gScriptShared;

    if (data_0218be78[slot].id < 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        shared->items[slot].motionData[i] = src[i];
    }
    return 1;
}
