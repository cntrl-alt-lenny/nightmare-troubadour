#include "../game/ov011_shared.h"

extern int func_ov011_0228028c(int param0);
extern int func_ov011_02280060(int param0);

int func_ov011_02280010(void) {
    Ov011_0227da00 *ptr = &data_ov011_02292660;
    int state = ptr->unkbfd;
    int flags = 0;

    if (state != 0) {
        flags |= func_ov011_0228028c(state);
        flags |= func_ov011_02280060(state) << 1;
        if (flags == 3) {
            state = 0;
        } else {
            state++;
        }
    }
    ptr->unkbfd = state;
    return 1;
}
