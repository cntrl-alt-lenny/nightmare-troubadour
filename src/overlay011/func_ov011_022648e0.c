#include "game/ov011_shared.h"
#include "game/ov000_shared.h"

extern Ov011_0227906c data_ov011_0227906c;
extern Ov000_02279324 data_ov011_02279324;
extern void func_ov011_0226472c(int param0, int param1);
extern void func_ov011_0226314c(int value);
extern int func_ov011_022658f0(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov011_02262fac(int value);

void func_ov011_022648e0(int value, int param1) {
    func_ov011_0226472c(data_ov011_0227906c.unk9f4_16, param1);
    func_ov011_0226314c(value);
    func_ov011_022658f0();
    func_ov011_02262fac(func_ov000_021b6bc8(&data_ov011_02279324));
}
