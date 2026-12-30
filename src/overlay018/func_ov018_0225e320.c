#include "game/ov018_shared.h"
#include "game/shared_scene.h"

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)

extern Ov018_022602c0 data_ov018_022602c0;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov018_0225e320(void)
{
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_02026f24();
    func_02027bd4();
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    REG_DB_BG0OFS = 0;
    gSharedState.extraFrames = data_ov018_022602c0.unk2c4_21;
    return 1;
}
