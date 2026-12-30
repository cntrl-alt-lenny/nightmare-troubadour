#include "../game/save.h"
#include "../game/shared_scene.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

typedef struct {
    char pad0[0x90];
    void *unk90;
    void *unk94;
} Unk_021c7b80;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC[3];
} Unk_021c798c;

extern Ov000_021c7654 data_ov000_02273078;
extern char data_02095c55[];
extern char data_0209341c[2][0x18];
extern char data_02093434[];
extern char data_02095c66[];
extern char data_02095c71[];

/* Empty parameter list: this caller passes a fourth argument (0 in r3), but
   the definition of func_ov000_021c51fc takes only (arg0, x, y). */
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern char *strcpy(char *dst, const char *src);
extern void func_020061a0(int arg0);
extern void func_02026d34(void);
extern void func_020279e4(void);
extern void func_02005adc(void);
extern void func_020073ac(void);

int func_ov000_021c1ec4(void) {
    Ov000_0225dcc4 *state = &data_ov000_02272b04;

    func_ov000_021c51fc(&data_ov000_02273078, 0x80, 0x60, 0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    REG_BG3OFS = (data_ov000_02272b04.unk4c / 4) & 0x1ff;
    REG_DB_BG3OFS = (data_ov000_02272b04.unk4c++ / 4) & 0x1ff;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -data_ov000_02272b04.unk44 / 4);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -data_ov000_02272b04.unk44 / 4);
    if (data_ov000_02272b04.unk44 < 0x40) {
        state->unk44++;
        return 0;
    }
    switch (state->unk40) {
    case 0:
        MI_CpuFill8(data_02095c55, 0, 0x11);
        strcpy(data_02095c55, state->unkc8);
        gSave.unk5cc_3 = gSave.language;
        break;
    case 1:
        MI_CpuFill8(data_0209341c[0], 0, 0x18);
        strcpy(data_0209341c[0], state->unkc8);
        gSharedState.deckNameLanguages[0] = gSave.language;
        break;
    case 2:
        MI_CpuFill8(data_02093434, 0, 0x18);
        strcpy(data_02093434, state->unkc8);
        gSharedState.deckNameLanguages[1] = gSave.language;
        break;
    case 3:
        MI_CpuFill8(data_02095c66, 0, 0xb);
        strcpy(data_02095c66, state->unkc8);
        break;
    case 4:
        MI_CpuFill8(data_02095c71, 0, 0xb);
        strcpy(data_02095c71, state->unkc8);
        break;
    }
    func_ov000_021c5728(&state->unk434);
    func_ov000_021c5728(&state->unk4CC);
    func_ov000_021c5534(&state->unk574);
    func_020061a0(1);
    func_020061a0(2);
    func_02026d34();
    func_020279e4();
    func_02005adc();
    func_020073ac();
    return 1;
}
