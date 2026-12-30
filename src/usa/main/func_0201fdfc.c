#include "../game/script_state.h"

int func_0201fdfc(int startFrame) {
    ScriptShared *shared = &gScriptShared;
    int i = 1;

    while (i < 0x100) {
        if (shared->items[i].id < 0) {
            break;
        }
        i++;
    }
    if (i == 0x100) {
        return -1;
    }
    shared->items[i].id = startFrame;
    return i;
}
