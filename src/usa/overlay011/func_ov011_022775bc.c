#include "../game/ov011_shared.h"

extern void func_ov011_02277630(void);
extern void func_ov011_02277668(void);

int func_ov011_022775bc(void) {
    Ov011_0226d06c *work = &data_ov011_02283eac;

    if (data_ov011_0228feac.unk9ec_16 == 0) {
        func_ov011_02277668();
        return 1;
    }
    if (work->unkc9ec_16 != 2) {
        return 0;
    }
    func_ov011_02277630();
    return 1;
}
