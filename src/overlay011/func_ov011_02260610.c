#include "game/ov011_shared.h"

extern Ov011_0227906c data_ov011_0227906c;
extern void func_ov011_02261e0c(void);
extern void func_ov011_022648e0(int, int);

void func_ov011_02260610(void)
{
    func_ov011_02261e0c();
    data_ov011_0227906c.unk9ec_16 = 0;
    func_ov011_022648e0(1, 1);
}
