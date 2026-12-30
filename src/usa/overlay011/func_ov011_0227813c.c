#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

void func_ov011_0227813c(void)
{
    Ov000Curve *list = &data_ov011_02290164;
    Ov011_0226d06c *work = &data_ov011_02283eac;

    if (data_ov011_022907ac.unkea < (int)func_ov000_021b4b28(list)) {
        work->unkc9ea = (int)func_ov000_021b4b28(list);
        work->unkc9ec = 0;
    } else if (work->unkc9ea >= (int)func_ov000_021b4b28(list) + 5) {
        work->unkc9ea = (int)func_ov000_021b4b28(list) + 4;
        work->unkc9ec = 0;
    }
}
