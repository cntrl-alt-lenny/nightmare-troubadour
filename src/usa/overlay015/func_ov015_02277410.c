#include "../game/ov015_entry.h"
#include "../game/ov000_shared.h"

int func_ov015_02277410(void) {
    Ov015Entry *entries = data_ov015_022822c4;
    int i;

    for (i = data_ov015_02282348.unk491; i < data_ov015_02282348.unk490; i++) {
        if (entries[i].unk1C_21 && entries[i].unk18_0 && !entries[i].unk18_1) {
            return 1;
        }
    }
    return 0;
}
