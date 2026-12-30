#include "game/ov011_shared.h"

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_0226472c(int index, int value);
extern unsigned int func_ov011_02260584(void);
extern void func_ov011_022630a0(void);
extern void func_ov011_0226314c(int value);
extern int func_ov011_022658f0(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov011_02262fac(int value);
extern int func_ov011_0226554c(void);

void func_ov011_022604c4(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    func_ov011_0226472c(data_ov011_0227906c.unk9f4_16, 1);
    if (func_ov011_02260584() == 2) {
        func_ov011_022630a0();
    } else {
        func_ov011_0226314c(1);
    }
    func_ov011_022658f0();
    func_ov011_02262fac(func_ov000_021b6bc8(work->unkc2b8));
    func_ov011_0226554c();
}
