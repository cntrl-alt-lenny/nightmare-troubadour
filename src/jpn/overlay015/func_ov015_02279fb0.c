#include "../game/ov000_shared.h"
#include "../game/shared_scene.h"

extern int func_020190f0(void);
extern void func_02013254(int id);
extern int func_0201362c(void);
extern void *func_0202d1bc(int a, int b, int c, int d);

void func_ov015_02279fb0(void) {
    int track = data_ov015_02280108.unk494_0 ? 6 : 5;
    int override = func_020190f0();

    if (override != 0) {
        track = override;
    }
    func_02013254(9);
    if (func_0201362c()) {
        return;
    }
    if (track == 0) {
        return;
    }
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = track;
    func_0202d1bc(track, 1, 0, -1);
}
