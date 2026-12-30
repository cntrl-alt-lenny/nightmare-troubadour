#include "../game/ov011_shared.h"

int func_ov011_02277e20(void) {
    Ov011_0226d06c *data = &data_ov011_02281ccc;
    int result = 1;
    int inRange;

    if (data_ov011_0228dccc.unk9f0_0 != 0) {
        return result;
    }
    if (data->unkc9f0_4 != 0) {
        return result;
    }
    inRange = 0;
    if (data->unkc9f0_8 != 0 && data->unkc9f0_8 <= 3) {
        inRange = 1;
    }
    if (!inRange) {
        result = 0;
    }
    return result;
}
