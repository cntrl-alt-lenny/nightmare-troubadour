#include "../game/ov015_shared.h"
#include "../game/scene2d.h"

extern void func_ov015_0227abb0(void);

void func_ov015_0227a6e8(void) {
    data_ov015_022805f4.unk68_11 = 1;
    data_ov015_022805f4.unk68_19 = 0x40;
    Ov000_HidePlanes(1, 0xe);
    Ov000_UpdateScreens();
    func_ov015_0227abb0();
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
}
