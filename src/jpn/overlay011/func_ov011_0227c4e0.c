#include "../game/ov011_shared.h"

extern int func_ov011_0227d368(int value);
extern int func_ov011_0227d4c0(int value);
extern int func_ov011_0227d0b0(int value);
extern int func_ov011_0227c848(void);

void func_ov011_0227c4e0(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;
    int value = data_ov011_02292328.unk32c_19;
    int flags = 0;

    if (value != 0) {
        flags |= func_ov011_0227d368(value);
        flags |= func_ov011_0227d4c0(value) << 1;
        flags |= func_ov011_0227d0b0(value) << 2;
        if (flags == 7) {
            value = 0;
        } else {
            value++;
        }
    }
    ptr->unk232c_19 = (u8)value;
    func_ov011_0227c848();
}
