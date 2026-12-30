#include "game/ov011_shared.h"

extern Ov011_0227da00 data_ov011_0227da00;
extern int func_ov011_0226b618(int param0);
extern int func_ov011_0226b3ec(int param0);

int func_ov011_0226b39c(void) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    int state = ptr->unkbfd;
    int flags = 0;

    if (state != 0) {
        flags |= func_ov011_0226b618(state);
        flags |= func_ov011_0226b3ec(state) << 1;
        if (flags == 3) {
            state = 0;
        } else {
            state++;
        }
    }
    ptr->unkbfd = state;
    return 1;
}
