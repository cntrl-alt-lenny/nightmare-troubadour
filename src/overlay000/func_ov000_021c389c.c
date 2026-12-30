#include "game/ov000_shared.h"

extern Ov000State data_ov000_0225d1d4;
extern void func_ov000_021c3f34(int arg0);

int func_ov000_021c389c(Ov000_021c36e8 *entry) {
    data_ov000_0225d1d4.unk8 = 0;
    func_ov000_021c3f34(entry->unk4);
    return 0;
}
