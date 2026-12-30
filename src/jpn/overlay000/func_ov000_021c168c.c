#include "../game/ov000_shared.h"

extern void func_ov000_021c1d24(int arg0);

int func_ov000_021c168c(Ov000_021c36e8 *entry) {
    data_ov000_02272024.unk8 = 0;
    func_ov000_021c1d24(entry->unk4);
    return 0;
}
