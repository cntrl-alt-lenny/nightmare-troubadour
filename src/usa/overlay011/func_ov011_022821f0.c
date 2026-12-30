#include "../game/ov011_shared.h"

extern int func_ov011_0228246c(int param0);
extern int func_ov011_02282240(int param0);

int func_ov011_022821f0(void) {
    Ov011_0227da00 *ptr = &data_ov011_02294840;
    int state = ptr->unkbfd;
    int flags = 0;

    if (state != 0) {
        flags |= func_ov011_0228246c(state);
        flags |= func_ov011_02282240(state) << 1;
        if (flags == 3) {
            state = 0;
        } else {
            state++;
        }
    }
    ptr->unkbfd = state;
    return 1;
}
