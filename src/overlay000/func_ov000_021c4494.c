#include "game/save.h"
#include "game/ov000_curve.h"
#include "game/ov000_shared.h"
#include "game/main_shared.h"
#include "game/ov000_core.h"
#include "game/scene2d.h"

typedef struct CellAnimation CellAnimation;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    CellAnimation *unk10;
    char pad14[0x84];
} Unk_021c7a10;

extern void func_ov000_021c4c28(void);
extern void func_ov000_021c6338(void);
extern void func_ov000_021c4ae4(void);
extern void func_ov000_021c4924(void);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

int func_ov000_021c4494(void) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int mode;

    state->unk50 = 0;
    if (state->unk44 > 0) {
        state->unk44--;
    }
    func_ov000_021c4c28();
    func_ov000_021c7654(&state->model, 0x80, 0x60, state->unk4c);
    func_ov000_021c6338();
    func_ov000_021c4ae4();
    func_ov000_021c4924();
    if (state->unk420.total > state->unk420.page) {
        func_ov000_021c7a10(&state->unk4cc, 2, 0xe3, (state->unk420.action == 1) + 0x27, 1, 0);
        func_ov000_021c7a10(&state->unk4cc, 2, 0xe3, func_ov000_021b6cbc(&state->unk420), 1,
                            (state->unk420.action == 3) * 2 + 1);
        func_ov000_021c7a10(&state->unk4cc, 2, 0xe3, (state->unk420.action == 5) + 0x8b, 1, 2);
    }
    switch (state->unk5c) {
    case 0:
    case 3:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    }
    func_ov000_021c7a10(&state->unk4cc, 2, 0xd, 0x26, 1, mode + 0x14);
    func_ov000_021c7a10(&state->unk4cc, 2, mode * 0x38 + 0x34, 0xaa, 1, mode + 4);
    if (data_02094c60.unk42 & 0x200) {
        func_ov000_021c7a10(&state->unk4cc, 2, 0, 0xa7, 1, 7);
    }
    if (data_02094c60.unk42 & 0x100) {
        func_ov000_021c7a10(&state->unk4cc, 2, 0xd8, 0xa7, 1, 8);
    }
    if (state->unk5c != 3) {
        if ((state->unk4c & 0x10) == 0) {
            func_ov000_021c7a10(&state->unk4cc, 2, 0x22, 0x78, 1, 0x18);
        }
        func_ov000_021c7a10(&state->unk4cc, 2, 0x20, 0x48, 2, 0x19);
        func_ov000_021c7a10(&state->unk4cc, 2, 0x20, 0x58, 2, 0x1a);
    }
    func_ov000_021c7a10(&state->firstIcon, 1, 0x64, 8, 1, 0);
    func_ov000_021c7a10(&state->firstIcon, 1, 0, 0x28, 1, 1);
    switch (state->unk40) {
    case 0:
        break;
    case 1:
    case 2:
        if (gSave.language == 5) {
            func_ov000_021c7a10(&state->firstIcon, 1, 0x10, 0x28, 1, 1);
        }
        break;
    case 3:
    case 4:
        if (gSave.language == 4) {
            func_ov000_021c7a10(&state->firstIcon, 1, 0x10, 0x28, 1, 1);
        } else if (gSave.language == 5) {
            func_ov000_021c7a10(&state->firstIcon, 1, 0x24, 0x28, 1, 1);
        }
        break;
    }
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -state->unk44);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -state->unk44);
    REG_BG3OFS = (state->unk4c / 4) & 0x1ff;
    REG_DB_BG3OFS = (state->unk4c++ / 4) & 0x1ff;
    return state->unk48;
}
