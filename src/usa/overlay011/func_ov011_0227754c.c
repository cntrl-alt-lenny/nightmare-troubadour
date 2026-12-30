#include "../game/ov011_shared.h"

extern int func_ov011_0227a000(void);

int func_ov011_0227754c(void) {
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int result = 0;

    if (func_ov011_0227a000() == 0) {
        int ready = work->unkc9ec_16 == 0 || work->unkc9ec_16 == 2;

        if (ready) {
            result = 1;
        }
    }
    return result;
}
