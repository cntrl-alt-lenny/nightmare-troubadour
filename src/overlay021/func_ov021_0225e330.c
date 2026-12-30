#include <nitro/gx.h>
#include "game/memory.h"
#include "game/ov021_shared.h"
#include "game/shared_scene.h"
#include "game/scene2d.h"

extern Ov021_02262028 data_ov021_02262474;
extern Ov021_02262028 data_ov021_02262494;
extern Ov021_02262028 data_ov021_022624b4;
extern Ov021_0225f894 data_ov021_022623ac;
extern Ov021_0225f894 data_ov021_02262410;

extern void func_02005be4(void);
extern void func_02027bd4(void);
extern void Scene_SetFunction(int (*scene)(void));
extern int func_020119d4(void);

int func_ov021_0225e330(void) {
    func_ov021_02262028(&data_ov021_02262474);
    func_ov021_02262028(&data_ov021_02262494);
    func_ov021_02262028(&data_ov021_022624b4);
    func_ov021_0225f894(&data_ov021_022623ac);
    func_ov021_0225f894(&data_ov021_02262410);
    func_020062a8(1);
    func_020062a8(2);
    func_02005be4();
    func_02027bd4();
    func_020074b8();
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
    gSharedState.firstPlayer = gSharedState.player ^ data_ov021_022622e0.unk54;
    Scene_SetFunction(func_020119d4);
    return 1;
}
