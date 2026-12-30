#include "../game/script_state.h"

extern void func_02006c94(void *arg0);

int func_0201f210(void) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;
    short index = data_0218f034.unk16;

    if (index != data_0218f034.unk14) {
        do {
            entry = &shared->loads[index];
            if (entry->data != 0) {
                func_02006c94(entry->data);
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
