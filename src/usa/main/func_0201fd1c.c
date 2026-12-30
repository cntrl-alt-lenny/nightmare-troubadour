#include "../game/script_state.h"

typedef struct ScriptMotionCommand ScriptMotionCommand;

ScriptMotionCommand **func_0201fd1c(int index, int *startFrame) {
    ScriptShared *shared = &gScriptShared;

    if (data_0218bf78[index].id < 0) {
        return 0;
    }
    if (startFrame != 0) {
        *startFrame = shared->items[index].id;
    }
    return &shared->items[index].command;
}
