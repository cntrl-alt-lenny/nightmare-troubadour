#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"
#include "../game/scene2d.h"

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_ov016_02276ad0(void);
extern Main_02019a88 *func_02019880(void);
extern void func_020061a0(int);
extern void func_020073ac(void);
extern void VBlank_ClearCallback(void);
extern void func_ov000_021c1448(int arg0);
extern void func_ov000_021bfb00(int value);

int func_ov016_02273160(void) {
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    if (data_ov016_0227dec0.unk898 != 2 && data_ov016_0227dec0.unk898 != 3 && gSharedState.result < 10) {
        gSharedState.result = func_ov016_02276ad0();
    }
    if (gSharedState.result == 10 || gSharedState.result == 11 || gSharedState.result == 20) {
        func_02019880()->unk488_2 = 15;
    } else {
        func_02019880()->unk488_2 = func_ov016_02276ad0();
    }
    func_020061a0(1);
    func_020061a0(2);
    func_020073ac();
    VBlank_ClearCallback();
    func_ov000_021c1448(0);
    func_ov000_021bfb00(1);
    return 1;
}
