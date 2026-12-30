#include "../game/ov015_entry.h"

Ov015Entry *func_ov015_0227b7b4(Ov015Entry *entries, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (entries[i].unk1C_12) {
            return &entries[i];
        }
    }
    return 0;
}
