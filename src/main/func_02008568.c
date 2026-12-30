#include "game/main_shared.h"
#include <nitro/mi.h>
#include "game/save.h"

extern Main_020974a8 data_020974a8;
extern void func_02019240(void);
extern void func_02007e64(void);
extern int func_020085dc(void);
extern void func_02008664(void);
extern void func_02010d84(void);

void func_02008568(void) {
    MI_CpuFill8(&gSave, 0, sizeof(gSave));
    func_02019240();
    func_02007e64();
    data_020974a8.unkf4 = 1;
    gSave.language = func_020085dc();
    func_02008664();
    gSave.unkc58 = -1;
    func_02010d84();
}
