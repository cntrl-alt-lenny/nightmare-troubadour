#include "../game/ov011_shared.h"
#include "../game/ov000_curve.h"

extern void func_ov011_0227b74c(int index, int value);
extern unsigned int func_ov011_022775a4(void);
extern void func_ov011_0227a0c0(void);
extern void func_ov011_0227a16c(int value);
extern int func_ov011_0227c910(void);
extern void func_ov011_02279fcc(int value);
extern int func_ov011_0227c56c(void);

void func_ov011_022774e4(void) {
    Ov011_0226d06c *work = &data_ov011_02283eac;

    func_ov011_0227b74c(data_ov011_0228feac.unk9f4_16, 1);
    if (func_ov011_022775a4() == 2) {
        func_ov011_0227a0c0();
    } else {
        func_ov011_0227a16c(1);
    }
    func_ov011_0227c910();
    func_ov011_02279fcc(func_ov000_021b4b28(&work->scroll));
    func_ov011_0227c56c();
}
