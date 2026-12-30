#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

void func_ov011_0227875c(void) {
    Ov011_0226d06c *data = &data_ov011_02283eac;
    Ov000Curve *list = &data_ov011_02290164;

    if (data_ov011_022907ac.unkea < (int)func_ov000_021b4b28(list)) {
        data->unkc9ea = (int)func_ov000_021b4b28(list);
    } else if (data->unkc9ea >= (int)func_ov000_021b4b28(list) + 4) {
        data->unkc9ea = (int)func_ov000_021b4b28(list) + 3;
    }
}
