#include "game/ov011_shared.h"

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

int func_ov011_02264ca0(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;

    if (data_ov011_0227906c.unk9ec_16 == 2 || data->unkc9ec_16 == 3) {
        return 1;
    }
    return 0;
}
