#include "../game/script_state.h"

extern void func_02006c64(void *arg0);

int func_0201f1c8(void) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;
    short index = data_0218ef34.unk16;

    if (index != data_0218ef34.unk14) {
        do {
            entry = &shared->loads[index];
            if (entry->data != 0) {
                func_02006c64(entry->data);
                entry->data = 0;
            }
            shared->unk3114++;
            if (shared->unk3114 >= SCRIPT_LOADS) {
                shared->unk3114 = 0;
            }
            index = shared->unk3116;
        } while (index != shared->unk3114);
    }
    return 1;
}
