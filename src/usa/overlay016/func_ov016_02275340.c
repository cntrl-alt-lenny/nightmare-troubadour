#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"
#include "../game/scene2d.h"

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_ov016_02278cb0(void);
extern Main_02019a88 *func_020198c8(void);
extern void func_020061d0(int);
extern void func_020073dc(void);
extern void VBlank_ClearCallback(void);
extern void func_ov000_021c1544(int arg0);
extern void func_ov000_021bfbfc(int value);

int func_ov016_02275340(void) {
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    if (data_ov016_022800a0.unk898 != 2 && data_ov016_022800a0.unk898 != 3 && gSharedState.result < 10) {
        gSharedState.result = func_ov016_02278cb0();
    }
    if (gSharedState.result == 10 || gSharedState.result == 11 || gSharedState.result == 20) {
        func_020198c8()->unk488_2 = 15;
    } else {
        func_020198c8()->unk488_2 = func_ov016_02278cb0();
    }
    func_020061d0(1);
    func_020061d0(2);
    func_020073dc();
    VBlank_ClearCallback();
    func_ov000_021c1544(0);
    func_ov000_021bfbfc(1);
    return 1;
}
