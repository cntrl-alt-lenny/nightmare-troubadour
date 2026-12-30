#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

void func_ov011_02275f5c(void)
{
    Ov000Curve *list = &data_ov011_0228df84;
    Ov011_0226d06c *work = &data_ov011_02281ccc;

    if (data_ov011_0228e5cc.unkea < (int)func_ov000_021b4a28(list)) {
        work->unkc9ea = (int)func_ov000_021b4a28(list);
        work->unkc9ec = 0;
    } else if (work->unkc9ea >= (int)func_ov000_021b4a28(list) + 5) {
        work->unkc9ea = (int)func_ov000_021b4a28(list) + 4;
        work->unkc9ec = 0;
    }
}
