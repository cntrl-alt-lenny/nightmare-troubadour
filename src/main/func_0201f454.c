#include "game/script_state.h"

int func_0201f454(void) {
    ScriptShared *shared = &gScriptShared;

    if (data_021908f4.unk14 > data_021908f4.unk16) {
        return shared->unk3114 - shared->unk3116;
    }
    if (shared->unk3114 < shared->unk3116) {
        return shared->unk3114 - shared->unk3116 + 0x80;
    }
    return 0;
}
