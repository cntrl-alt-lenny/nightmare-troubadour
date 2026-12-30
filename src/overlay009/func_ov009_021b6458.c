#include "game/ov009_shared.h"
#include "game/shared_scene.h"

extern Ov009_021b6954 data_ov009_021b6954;

extern int func_ov009_021b6854(void **handle);
extern int func_0201f2cc(void);
extern void func_020074b8(void);

int func_ov009_021b6458(void) {
    gSharedState.extraFrames = data_ov009_021b6954.unk10 == 0;
    gSharedState.version = 0;
    func_ov009_021b6854((void **)&data_ov009_021b6954);
    func_0201f2cc();
    func_020074b8();
    return 1;
}
