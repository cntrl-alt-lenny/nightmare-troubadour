#include "game/ov015_shared.h"

#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)

extern Ov015_0226b9c4 data_ov015_0226b9c4;
extern void Ov000_HidePlanes(int screen, int planes);
extern void Ov000_UpdateScreens(void);
extern void func_ov015_02265d2c(void);

void func_ov015_02265858(void) {
    data_ov015_0226b9c4.unk68_11 = 1;
    data_ov015_0226b9c4.unk68_19 = 0x40;
    Ov000_HidePlanes(1, 0xe);
    Ov000_UpdateScreens();
    func_ov015_02265d2c();
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
}
