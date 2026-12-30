#include "game/ov015_entry.h"
#include "game/ov000_shared.h"

extern Ov015State data_ov015_0226b4a8;

Ov015Entry *func_ov015_02264738(int id) {
    Ov015Entry *entries = data_ov015_0226b424;
    int i;

    for (i = 0; i < data_ov015_0226b4a8.unk490; i++) {
        if (id == entries[i].unk20) {
            return &entries[i];
        }
    }
    return 0;
}
