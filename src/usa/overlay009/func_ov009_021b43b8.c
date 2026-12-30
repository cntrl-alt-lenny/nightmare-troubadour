#include "../game/ov009_shared.h"
#include "../game/shared_scene.h"

extern int func_ov009_021b47b4(void **handle);
extern int func_0201f124(void);
extern void func_020073dc(void);

int func_ov009_021b43b8(void) {
    gSharedState.result = data_ov009_021b48b4.unk10 == 0;
    gSharedState.choice = 0;
    func_ov009_021b47b4((void **)&data_ov009_021b48b4);
    func_0201f124();
    func_020073dc();
    return 1;
}
