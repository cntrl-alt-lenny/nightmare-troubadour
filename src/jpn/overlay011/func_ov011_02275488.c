#include "../game/ov011_shared.h"

extern void func_ov011_02277ae0(void);
extern void func_ov011_02277ee0(void);
extern void func_ov000_021b96bc(int index);
extern void func_ov011_0227956c(int index, int value);

void func_ov011_02275488(void) {
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    int i;

    func_ov011_02277ae0();
    data_ov011_0228dccc.unk9ec_16 = 2;
    func_ov011_02277ee0();
    for (i = 0; i < 4; i++) {
        func_ov000_021b96bc(i);
    }
    func_ov011_0227956c(work->unkc9f4_16, 1);
}
