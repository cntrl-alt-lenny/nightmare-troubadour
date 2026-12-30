#include "../game/ov015_shared.h"
#include "../game/scene2d.h"

extern void func_ov015_0227cd90(void);

void func_ov015_0227c8c8(void) {
    data_ov015_02282834.unk68_11 = 1;
    data_ov015_02282834.unk68_19 = 0x40;
    Ov000_HidePlanes(1, 0xe);
    Ov000_UpdateScreens();
    func_ov015_0227cd90();
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
}
