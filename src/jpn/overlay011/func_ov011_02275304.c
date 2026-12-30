#include "../game/ov011_shared.h"
#include "../game/ov000_curve.h"

extern void func_ov011_0227956c(int index, int value);
extern unsigned int func_ov011_022753c4(void);
extern void func_ov011_02277ee0(void);
extern void func_ov011_02277f8c(int value);
extern int func_ov011_0227a730(void);
extern void func_ov011_02277dec(int value);
extern int func_ov011_0227a38c(void);

void func_ov011_02275304(void) {
    Ov011_0226d06c *work = &data_ov011_02281ccc;

    func_ov011_0227956c(data_ov011_0228dccc.unk9f4_16, 1);
    if (func_ov011_022753c4() == 2) {
        func_ov011_02277ee0();
    } else {
        func_ov011_02277f8c(1);
    }
    func_ov011_0227a730();
    func_ov011_02277dec(func_ov000_021b4a28(&work->scroll));
    func_ov011_0227a38c();
}
