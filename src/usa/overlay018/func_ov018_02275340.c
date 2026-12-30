#include "../game/ov018_shared.h"
#include "../game/shared_scene.h"
#include "../game/scene2d.h"

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026d7c(void);
extern void func_02027a2c(void);
extern void func_020061d0(int);
extern void func_020073dc(void);

int func_ov018_02275340(void)
{
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_02026d7c();
    func_02027a2c();
    func_020061d0(1);
    func_020061d0(2);
    func_020073dc();
    REG_DB_BG0OFS = 0;
    gSharedState.result = data_ov018_022772a0.unk2c4_21;
    return 1;
}
