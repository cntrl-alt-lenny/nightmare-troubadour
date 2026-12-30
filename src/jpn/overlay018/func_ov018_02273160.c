#include "../game/ov018_shared.h"
#include "../game/shared_scene.h"
#include "../game/scene2d.h"

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026d34(void);
extern void func_020279e4(void);
extern void func_020061a0(int);
extern void func_020073ac(void);

int func_ov018_02273160(void)
{
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_02026d34();
    func_020279e4();
    func_020061a0(1);
    func_020061a0(2);
    func_020073ac();
    REG_DB_BG0OFS = 0;
    gSharedState.result = data_ov018_022750c0.unk2c4_21;
    return 1;
}
