#include "../game/script_state.h"

typedef struct ScriptMotionCommand ScriptMotionCommand;

int Script_FreeMotionSlot(int slot) {
    ScriptShared *shared = &gScriptShared;

    if (data_0218bf78[slot].id < 0) {
        return 0;
    }
    shared->items[slot].id = -1;
    return 1;
}
