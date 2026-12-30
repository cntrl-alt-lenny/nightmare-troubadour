#include "../game/ov000_object.h"
#include "../game/ov011_work.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_core.h"

extern int func_ov011_0227d2c0(void);
extern void func_ov011_022756c4(void);
extern void func_ov011_022787f0(void);
extern void func_ov011_0227d2e4(void);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);
extern void G3d_ResetDrawingState(void);
extern void func_ov000_021b6148(void);
extern int func_ov000_021b811c(Ov000Object *obj);
extern void func_ov000_021b806c(Ov000Object *obj);
extern void func_ov011_02275a88(void);
extern u32 func_ov011_02281ad8(void);
extern int func_ov011_02276dd0(void);
extern void func_ov011_02278dd4(void);
extern int func_ov011_0227d6cc(void);
extern void func_ov011_0227bf54(void);
extern int func_ov011_02281c28(void);
extern int func_ov011_02276c68(void);
extern void func_ov011_0227be50(void);
extern int func_ov011_0227d58c(void);
extern int func_ov011_02281b98(void);
extern void func_ov011_022766f0(Ov011ObjectGroup *group);
extern void func_ov011_02276900(Ov000Object *objs);
extern void func_ov000_021b9694(void);

int func_ov011_02275520(void) {
    Ov011Work *work = &data_ov011_02283124;
    Ov000Object *obj;

    if (func_ov011_0227d2c0() != 0 && work->unkd44 != 4) {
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
        func_ov011_022756c4();
        break;
    case 2:
        func_ov011_022756c4();
        break;
    case 3:
        work->unkd44 = 1;
        break;
    }
    func_ov011_022787f0();
    func_ov011_0227d2e4();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    G3d_ResetDrawingState();
    func_ov000_021b6148();
    obj = &work->unke4;
    func_ov000_021b811c(obj);
    func_ov000_021b806c(obj);
    func_ov011_02275a88();
    if (func_ov011_02281ad8() == 0 && !data_ov011_02294840.unkc00_16) {
        func_ov011_02276dd0();
    } else {
        func_ov011_02278dd4();
    }
    func_ov011_0227d6cc();
    func_ov011_0227bf54();
    func_ov011_02281c28();
    func_ov011_02276c68();
    func_ov011_0227be50();
    func_ov011_0227d58c();
    func_ov011_02281b98();
    func_ov011_022766f0(&work->unk9b8);
    func_ov011_02276900(work->unk9b8.unk0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 0;
    func_ov000_021b9694();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return 0;
}
