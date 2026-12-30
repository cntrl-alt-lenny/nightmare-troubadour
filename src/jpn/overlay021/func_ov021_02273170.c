#include <nitro/gx.h>
#include "../game/memory.h"
#include "../game/ov021_shared.h"
#include "../game/shared_scene.h"
#include "../game/scene2d.h"

extern Ov021_02262028 data_ov021_02277294;
extern Ov021_02262028 data_ov021_022772b4;
extern Ov021_02262028 data_ov021_022772d4;
extern Ov021_0225f894 data_ov021_022771cc;
extern Ov021_0225f894 data_ov021_02277230;

extern void func_02005adc(void);
extern void func_020279e4(void);
extern void Scene_SetFunction(int (*scene)(void));
extern int func_020117e0(void);

int func_ov021_02273170(void) {
    func_ov021_02276e64(&data_ov021_02277294);
    func_ov021_02276e64(&data_ov021_022772b4);
    func_ov021_02276e64(&data_ov021_022772d4);
    func_ov021_022746d4(&data_ov021_022771cc);
    func_ov021_022746d4(&data_ov021_02277230);
    func_020061a0(1);
    func_020061a0(2);
    func_02005adc();
    func_020279e4();
    func_020073ac();
    REG_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT &= ~0x1f00;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    gSharedState.firstPlayer = gSharedState.player ^ data_ov021_02277100.unk54;
    Scene_SetFunction(func_020117e0);
    return 1;
}
