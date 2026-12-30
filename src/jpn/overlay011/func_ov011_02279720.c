#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

extern void func_ov011_0227956c(int param0, int param1);
extern void func_ov011_02277f8c(int value);
extern int func_ov011_0227a730(void);
extern void func_ov011_02277dec(int value);

void func_ov011_02279720(int value, int param1) {
    func_ov011_0227956c(data_ov011_0228dccc.unk9f4_16, param1);
    func_ov011_02277f8c(value);
    func_ov011_0227a730();
    func_ov011_02277dec(func_ov000_021b4a28(&data_ov011_0228df84));
}
