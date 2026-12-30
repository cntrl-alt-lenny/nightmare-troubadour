#include "../game/script_state.h"

int func_020218a4(ScriptObjectState *object) {
    if (object->pc == 0) {
        return 0;
    }
    object->pc = 0;
    return 1;
}
