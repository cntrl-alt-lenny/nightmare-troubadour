#include "../game/ov011_shared.h"

extern void func_ov011_02279cc0(void);
extern void func_ov011_0227a0c0(void);
extern void func_ov000_021b97bc(int index);
extern void func_ov011_0227b74c(int index, int value);

void func_ov011_02277668(void) {
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int i;

    func_ov011_02279cc0();
    data_ov011_0228feac.unk9ec_16 = 2;
    func_ov011_0227a0c0();
    for (i = 0; i < 4; i++) {
        func_ov000_021b97bc(i);
    }
    func_ov011_0227b74c(work->unkc9f4_16, 1);
}
