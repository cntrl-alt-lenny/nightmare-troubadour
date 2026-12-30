#include "../game/ov011_shared.h"

extern void func_ov011_02275450(void);
extern void func_ov011_02275488(void);

int func_ov011_022753dc(void) {
    Ov011_0226d06c *work = &data_ov011_02281ccc;

    if (data_ov011_0228dccc.unk9ec_16 == 0) {
        func_ov011_02275488();
        return 1;
    }
    if (work->unkc9ec_16 != 2) {
        return 0;
    }
    func_ov011_02275450();
    return 1;
}
