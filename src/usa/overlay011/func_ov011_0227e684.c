#include "../game/ov011_shared.h"

extern void func_ov011_0227e6c0(void);

void func_ov011_0227e684(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;

    if (data_ov011_02294508.unk32c_19 == 10) {
        ptr->unk2330_ &= ~0x100;
    }
    func_ov011_0227e6c0();
}
