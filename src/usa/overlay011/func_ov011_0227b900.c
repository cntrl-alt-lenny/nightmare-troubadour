#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

extern void func_ov011_0227b74c(int param0, int param1);
extern void func_ov011_0227a16c(int value);
extern int func_ov011_0227c910(void);
extern void func_ov011_02279fcc(int value);

void func_ov011_0227b900(int value, int param1) {
    func_ov011_0227b74c(data_ov011_0228feac.unk9f4_16, param1);
    func_ov011_0227a16c(value);
    func_ov011_0227c910();
    func_ov011_02279fcc(func_ov000_021b4b28(&data_ov011_02290164));
}
