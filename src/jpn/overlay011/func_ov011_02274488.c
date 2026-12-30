#include "../game/ov011_work.h"
#include "../game/ov011_shared.h"

extern int func_ov000_021ba848(int unk0);

int func_ov011_02274488(void) {
    Ov011Work *work = &data_ov011_02280f44;

    if (data_ov011_02292660.unkc00_16 && data_ov011_02292660.unkbfe != 0) {
        return 0;
    }
    if (func_ov000_021ba848(1) < 0x28) {
        return 0;
    }
    if (data_ov011_02280f44.unkd40 == 1 && work->unkd3c != func_ov000_021ba848(2)) {
        return 0;
    }
    return 1;
}
