#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void func_020061a0(int);
extern void func_020073ac(void);
extern void VBlank_ClearCallback(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);

int func_ov015_0227b304(void) {
    func_020061a0(1);
    func_020061a0(2);
    func_020073ac();
    REG_BG2OFS = 0;
    VBlank_ClearCallback();
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    return 1;
}
