#include "../game/ov015_entry.h"
#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"

extern void func_ov015_022751a8(Ov015Entry *entry);
extern int func_ov015_02279528(void);

void func_ov015_022750b4(int id) {
    Ov015Work *work = &data_ov015_0227f108;
    Ov015Entry *entries = data_ov015_02280084;
    int i;

    if (data_ov015_02280108.unk4D8 != 0) {
        return;
    }
    if (id != 0) {
        for (i = work->unk1491; i < work->unk1490; i++) {
            if (id == entries[i].unk20) {
                func_ov015_022751a8(&entries[i]);
            }
        }
    } else {
        for (i = work->unk1491; i < work->unk1490; i++) {
            if (entries[i].unk20 != func_ov015_02279528()) {
                func_ov015_022751a8(&entries[i]);
            }
        }
    }
}
