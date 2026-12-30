#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"

extern void func_ov015_0227d3a8(const char *path);

void func_ov015_0227c15c(void) {
    Ov015_02269924 *entry = &data_ov015_022807d0[data_ov015_02282348.unk494_0];

    func_ov015_0227d3a8(entry->unk1AC);
}
