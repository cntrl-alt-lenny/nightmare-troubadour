#include "game/ov015_entry.h"
#include "game/ov000_shared.h"

extern Ov015State data_ov015_0226b4a8;

int func_ov015_02260418(void) {
    Ov015Entry *entries = data_ov015_0226b424;
    int i;

    for (i = data_ov015_0226b4a8.unk491; i < data_ov015_0226b4a8.unk490; i++) {
        if (entries[i].unk1C_21 && entries[i].unk18_0 && !entries[i].unk18_1) {
            return 1;
        }
    }
    return 0;
}
