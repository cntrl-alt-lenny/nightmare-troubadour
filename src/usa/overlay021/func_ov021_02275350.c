#include <nitro/gx.h>
#include "../game/memory.h"
#include "../game/ov021_shared.h"
#include "../game/shared_scene.h"
#include "../game/scene2d.h"

extern Ov021_02262028 data_ov021_02279474;
extern Ov021_02262028 data_ov021_02279494;
extern Ov021_02262028 data_ov021_022794b4;
extern Ov021_0225f894 data_ov021_022793ac;
extern Ov021_0225f894 data_ov021_02279410;

extern void func_02005b0c(void);
extern void func_02027a2c(void);
extern void Scene_SetFunction(int (*scene)(void));
extern int func_02011820(void);

int func_ov021_02275350(void) {
    func_ov021_02279044(&data_ov021_02279474);
    func_ov021_02279044(&data_ov021_02279494);
    func_ov021_02279044(&data_ov021_022794b4);
    func_ov021_022768b4(&data_ov021_022793ac);
    func_ov021_022768b4(&data_ov021_02279410);
    func_020061d0(1);
    func_020061d0(2);
    func_02005b0c();
    func_02027a2c();
    func_020073dc();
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
    gSharedState.firstPlayer = gSharedState.player ^ data_ov021_022792e0.unk54;
    Scene_SetFunction(func_02011820);
    return 1;
}
