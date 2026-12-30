#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

void func_ov011_0227657c(void) {
    Ov011_0226d06c *data = &data_ov011_02281ccc;
    Ov000Curve *list = &data_ov011_0228df84;

    if (data_ov011_0228e5cc.unkea < (int)func_ov000_021b4a28(list)) {
        data->unkc9ea = (int)func_ov000_021b4a28(list);
    } else if (data->unkc9ea >= (int)func_ov000_021b4a28(list) + 4) {
        data->unkc9ea = (int)func_ov000_021b4a28(list) + 3;
    }
}
