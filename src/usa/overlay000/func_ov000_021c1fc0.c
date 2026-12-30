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

extern Ov000_021c7654 data_ov000_02275258;
extern char data_02095cb5[];
extern char data_0209347c[2][0x18];
extern char data_02093494[];
extern char data_02095cc6[];
extern char data_02095cd1[];

/* Empty parameter list: this caller passes a fourth argument (0 in r3), but
   the definition of func_ov000_021c52f8 takes only (arg0, x, y). */
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern char *strcpy(char *dst, const char *src);
extern void func_020061d0(int arg0);
extern void func_02026d7c(void);
extern void func_02027a2c(void);
extern void func_02005b0c(void);
extern void func_020073dc(void);

int func_ov000_021c1fc0(void) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;

    func_ov000_021c52f8(&data_ov000_02275258, 0x80, 0x60, 0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    REG_BG3OFS = (data_ov000_02274ce4.unk4c / 4) & 0x1ff;
    REG_DB_BG3OFS = (data_ov000_02274ce4.unk4c++ / 4) & 0x1ff;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -data_ov000_02274ce4.unk44 / 4);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -data_ov000_02274ce4.unk44 / 4);
    if (data_ov000_02274ce4.unk44 < 0x40) {
        state->unk44++;
        return 0;
    }
    switch (state->unk40) {
    case 0:
        MI_CpuFill8(data_02095cb5, 0, 0x11);
        strcpy(data_02095cb5, state->unkc8);
        gSave.unk5cc_3 = gSave.language;
        break;
    case 1:
        MI_CpuFill8(data_0209347c[0], 0, 0x18);
        strcpy(data_0209347c[0], state->unkc8);
        gSharedState.deckNameLanguages[0] = gSave.language;
        break;
    case 2:
        MI_CpuFill8(data_02093494, 0, 0x18);
        strcpy(data_02093494, state->unkc8);
        gSharedState.deckNameLanguages[1] = gSave.language;
        break;
    case 3:
        MI_CpuFill8(data_02095cc6, 0, 0xb);
        strcpy(data_02095cc6, state->unkc8);
        break;
    case 4:
        MI_CpuFill8(data_02095cd1, 0, 0xb);
        strcpy(data_02095cd1, state->unkc8);
        break;
    }
    func_ov000_021c5824(&state->unk434);
    func_ov000_021c5824(&state->unk4CC);
    func_ov000_021c5630(&state->unk574);
    func_020061d0(1);
    func_020061d0(2);
    func_02026d7c();
    func_02027a2c();
    func_02005b0c();
    func_020073dc();
    return 1;
}
