#include "../game/ov000_object.h"
#include "../game/ov011_work.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_core.h"

extern int func_ov011_0227b0e0(void);
extern void func_ov011_022734e4(void);
extern void func_ov011_02276610(void);
extern void func_ov011_0227b104(void);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G3d_ResetDrawingState(void);
extern void func_ov000_021b6048(void);
extern int func_ov000_021b801c(Ov000Object *obj);
extern void func_ov000_021b7f6c(Ov000Object *obj);
extern void func_ov011_022738a8(void);
extern u32 func_ov011_0227f8f8(void);
extern int func_ov011_02274bf0(void);
extern void func_ov011_02276bf4(void);
extern int func_ov011_0227b4ec(void);
extern void func_ov011_02279d74(void);
extern int func_ov011_0227fa48(void);
extern int func_ov011_02274a88(void);
extern void func_ov011_02279c70(void);
extern int func_ov011_0227b3ac(void);
extern int func_ov011_0227f9b8(void);
extern void func_ov011_02274510(Ov011ObjectGroup *group);
extern void func_ov011_02274720(Ov000Object *objs);
extern void func_ov000_021b9594(void);

int func_ov011_02273340(void) {
    Ov011Work *work = &data_ov011_02280f44;
    Ov000Object *obj;

    if (func_ov011_0227b0e0() != 0 && work->unkd44 != 4) {
        work->unkd44 = 4;
        Ov000_FadeOut(0, 0x10);
    }
    switch (work->unkd44) {
    case 0:
        if (Ov000_IsFadeOver()) {
            work->unkd44++;
        }
        break;
    case 4:
        if (Ov000_IsFadeOver()) {
            return 1;
        }
        break;
    case 1:
        func_ov011_022734e4();
        break;
    case 2:
        func_ov011_022734e4();
        break;
    case 3:
        work->unkd44 = 1;
        break;
    }
    func_ov011_02276610();
    func_ov011_0227b104();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    G3d_ResetDrawingState();
    func_ov000_021b6048();
    obj = &work->unke4;
    func_ov000_021b801c(obj);
    func_ov000_021b7f6c(obj);
    func_ov011_022738a8();
    if (func_ov011_0227f8f8() == 0 && !data_ov011_02292660.unkc00_16) {
        func_ov011_02274bf0();
    } else {
        func_ov011_02276bf4();
    }
    func_ov011_0227b4ec();
    func_ov011_02279d74();
    func_ov011_0227fa48();
    func_ov011_02274a88();
    func_ov011_02279c70();
    func_ov011_0227b3ac();
    func_ov011_0227f9b8();
    func_ov011_02274510(&work->unk9b8);
    func_ov011_02274720(work->unk9b8.unk0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    func_ov000_021b9594();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return 0;
}
