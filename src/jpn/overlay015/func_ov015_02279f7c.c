#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"

extern void func_ov015_0227b1c8(const char *path);

void func_ov015_02279f7c(void) {
    Ov015_02269924 *entry = &data_ov015_0227e58c[data_ov015_02280108.unk494_0];

    func_ov015_0227b1c8(entry->unk1AC);
}
