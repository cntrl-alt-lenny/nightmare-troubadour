#include "game/ov011_shared.h"

extern Ov011_0227d6c8 data_ov011_0227d6c8;
extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern void func_ov011_022676d0(void);

void func_ov011_02267694(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;

    if (data_ov011_0227d6c8.unk32c_19 == 10) {
        ptr->unk2330_ &= ~0x100;
    }
    func_ov011_022676d0();
}
