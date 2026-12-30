#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "../game/scene2d.h"

extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_02007e1c(void);
extern int func_020207e8(void);
extern void func_ov022_02276340(Ov022_0225f320 *arg0);
extern void func_020061d0(int);
extern void func_02005b0c(void);
extern void func_02026d7c(void);
extern void func_02027a2c(void);
extern void func_020073dc(void);

int func_ov022_0227bc58(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int left;

    scene->unk4c++;
    left = 12 - (scene->unk4c < 12 ? scene->unk4c : 12);
    REG_DB_BG2OFS = ((12 - left) << 18) & 0x1ff0000;
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 4, 0x3f, left, 16 - left);
    if (scene->unk4c < 16) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -scene->unk4c);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -scene->unk4c);
        return 0;
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    if (gSharedState.result == 0x32) {
        func_02007e1c();
    }
    func_020207e8();
    func_ov022_02276574(&scene->unk2B40);
    func_ov022_02276340(&scene->unk2c4c);
    func_020061d0(1);
    func_020061d0(2);
    func_02005b0c();
    func_02026d7c();
    func_02027a2c();
    func_020073dc();
    return 1;
}
