#include <nitro/gx.h>
#include "game/scene2d.h"
#include "game/memory.h"
#include "game/ov014_shared.h"
#include "game/shared_scene.h"

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)

int func_ov014_0225e320(void)
{
    Ov014_022601e0 *work = &data_ov014_022601e0;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    REG_POWCNT1 &= ~0x8000;
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    if (work->unk1a8_0) {
        gSharedState.result = 1;
        gSharedState.choice = work->unk1a8_1;
    } else {
        gSharedState.result = 0;
        gSharedState.choice = 0;
    }
    return 1;
}
