#include "game/ov011_shared.h"

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_02262ca0(void);
extern void func_ov011_022630a0(void);
extern void func_ov000_021bb868(int index);
extern void func_ov011_0226472c(int index, int value);

void func_ov011_02260648(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int i;

    func_ov011_02262ca0();
    data_ov011_0227906c.unk9ec_16 = 2;
    func_ov011_022630a0();
    for (i = 0; i < 4; i++) {
        func_ov000_021bb868(i);
    }
    func_ov011_0226472c(work->unkc9f4_16, 1);
}
