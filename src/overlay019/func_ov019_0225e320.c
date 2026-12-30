#include "game/shared_scene.h"
#include "game/ov019_shared.h"
#include "game/scene2d.h"

extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_020062a8(int);
extern void func_02005be4(void);
extern void func_02026f24(void);
extern void func_02027bd4(void);
extern void func_020074b8(void);

int func_ov019_0225e320(void)
{
    Ov019_0225ff24 *state = &data_ov019_0225ff24;

    if (state->unk40 < 0x10) {
        state->unk40++;
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -state->unk40);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -state->unk40);
        return 0;
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    gSharedState.result = state->unk48 + 1;
    func_ov019_0225fb00(&state->unk190);
    func_ov019_0225fd68(&state->unk50);
    func_ov019_0225fd68(&state->unkE8);
    func_020062a8(1);
    func_020062a8(2);
    func_02005be4();
    func_02026f24();
    func_02027bd4();
    func_020074b8();
    return 1;
}
