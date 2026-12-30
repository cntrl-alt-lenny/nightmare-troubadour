#include "game/ov000_shared.h"
#include "game/shared_scene.h"

extern Ov015State data_ov015_0226b4a8;

extern int func_020192f8(void);
extern int func_0201345c(int id);
extern int func_02013834(void);
extern void func_0202d7fc(int a, int b, int c, int d);

void func_ov015_0226517c(void) {
    int track = data_ov015_0226b4a8.unk494_0 ? 6 : 5;
    int override = func_020192f8();

    if (override != 0) {
        track = override;
    }
    func_0201345c(9);
    if (func_02013834()) {
        return;
    }
    if (track == 0) {
        return;
    }
    gSharedState.unkb68 = gSharedState.mode;
    gSharedState.mode = track;
    func_0202d7fc(track, 1, 0, -1);
}
