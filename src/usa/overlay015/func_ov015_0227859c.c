#include "../game/ov015_entry.h"
#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"

extern void func_ov015_02278670(void);
extern void func_ov015_022781f0(int value);
extern void func_ov015_0227870c(int value);

int func_ov015_0227859c(int kind, int id) {
    Ov015Work *work = &data_ov015_02281348;
    int i;
    int found;
    Ov015Entry *entry;

    for (i = 0; i < data_ov015_02282348.unk490; i++) {
        entry = &work->unkF7C[i];
        found = 1;
        if (entry->unk21 == kind) {
            if (kind == 0 && entry->unk20 != id) {
                found = 0;
            }
            if (found) {
                work->unk1450 = entry->unk4;
                work->unk1454 = entry->unk8;
                func_ov015_02278670();
                func_ov015_022781f0(1);
                func_ov015_0227870c(5);
                return 1;
            }
        }
    }
    return 0;
}
