#include "game/ov011_shared.h"

extern Ov011_0227d6c8 data_ov011_0227d6c8;
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern int func_ov011_022686f4(int value);
extern int func_ov011_0226884c(int value);
extern int func_ov011_02268374(int value);
extern int func_ov011_02267a38(void);

void func_ov011_022676d0(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    int value = data_ov011_0227d6c8.unk32c_19;
    int flags = 0;

    if (value != 0) {
        flags |= func_ov011_022686f4(value);
        flags |= func_ov011_0226884c(value) << 1;
        flags |= func_ov011_02268374(value) << 2;
        if (flags == 7) {
            value = 0;
        } else {
            value++;
        }
    }
    ptr->unk232c_19 = (u8)value;
    func_ov011_02267a38();
}
