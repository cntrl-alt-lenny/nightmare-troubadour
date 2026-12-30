#include "game/ov016_shared.h"
#include "game/shared_scene.h"

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

typedef struct {
    char pad0[0x488];
    u32 unk488_0 : 2;
    u32 unk488_2 : 4;
    u32 unk488_6 : 26;
} UnkStruct_02019a88;

extern Ov016Work data_ov016_02269080;
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int func_ov016_02261cac(void);
extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_020062a8(int);
extern void func_020074b8(void);
extern void VBlank_ClearCallback(void);
extern void func_ov000_021c3658(int arg0);
extern void func_ov000_021c1c90(int value);

int func_ov016_0225e320(void) {
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    if (data_ov016_02269080.unk898 != 2 && data_ov016_02269080.unk898 != 3 && gSharedState.extraFrames < 10) {
        gSharedState.extraFrames = func_ov016_02261cac();
    }
    if (gSharedState.extraFrames == 10 || gSharedState.extraFrames == 11 || gSharedState.extraFrames == 20) {
        func_02019a88()->unk488_2 = 15;
    } else {
        func_02019a88()->unk488_2 = func_ov016_02261cac();
    }
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    VBlank_ClearCallback();
    func_ov000_021c3658(0);
    func_ov000_021c1c90(1);
    return 1;
}
