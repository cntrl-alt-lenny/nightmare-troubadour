#include "../game/ov011_shared.h"

extern int func_ov011_0227a9a0(int value);

void func_ov011_0227a2a8(void) {
    Ov011_02279a78 *data = &data_ov011_0228e6d8;
    int count = data->unk104_1;
    int done;

    if (count <= 0) {
        return;
    }
    done = 0;
    done |= func_ov011_0227a9a0(count);
    if (done == 1) {
        count = 0;
    } else {
        count++;
    }
    data->unk104_1 = (u8)count;
}
