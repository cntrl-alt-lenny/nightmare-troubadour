#include "game/ov011_shared.h"

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;

extern void func_ov011_02260610(void);
extern void func_ov011_02260648(void);

int func_ov011_0226059c(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    if (data_ov011_0227906c.unk9ec_16 == 0) {
        func_ov011_02260648();
        return 1;
    }
    if (work->unkc9ec_16 != 2) {
        return 0;
    }
    func_ov011_02260610();
    return 1;
}
