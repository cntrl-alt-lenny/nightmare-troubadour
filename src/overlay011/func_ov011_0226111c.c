#include "game/ov011_shared.h"
#include "game/ov000_shared.h"
#include "game/ov000_curve.h"

void func_ov011_0226111c(void)
{
    Ov000Curve *list = &data_ov011_02279324;
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    if (data_ov011_0227996c.unkea < (int)func_ov000_021b6bc8(list)) {
        work->unkc9ea = (int)func_ov000_021b6bc8(list);
        work->unkc9ec = 0;
    } else if (work->unkc9ea >= (int)func_ov000_021b6bc8(list) + 5) {
        work->unkc9ea = (int)func_ov000_021b6bc8(list) + 4;
        work->unkc9ec = 0;
    }
}
