#include "game/script_state.h"

int func_02021a4c(ScriptObjectState *object) {
    if (object->pc == 0) {
        return 0;
    }
    object->pc = 0;
    return 1;
}
