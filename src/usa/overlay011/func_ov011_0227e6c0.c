#include "../game/ov011_shared.h"

extern int func_ov011_0227f548(int value);
extern int func_ov011_0227f6a0(int value);
extern int func_ov011_0227f290(int value);
extern int func_ov011_0227ea28(void);

void func_ov011_0227e6c0(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    int value = data_ov011_02294508.unk32c_19;
    int flags = 0;

    if (value != 0) {
        flags |= func_ov011_0227f548(value);
        flags |= func_ov011_0227f6a0(value) << 1;
        flags |= func_ov011_0227f290(value) << 2;
        if (flags == 7) {
            value = 0;
        } else {
            value++;
        }
    }
    ptr->unk232c_19 = (u8)value;
    func_ov011_0227ea28();
}
