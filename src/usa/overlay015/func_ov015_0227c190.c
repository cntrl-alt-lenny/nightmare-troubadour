#include "../game/ov000_shared.h"
#include "../game/shared_scene.h"

extern int func_02019138(void);
extern void func_0201329c(int id);
extern int func_02013674(void);
extern void *func_0202d1fc(int a, int b, int c, int d);

void func_ov015_0227c190(void) {
    int track = data_ov015_02282348.unk494_0 ? 6 : 5;
    int override = func_02019138();

    if (override != 0) {
        track = override;
    }
    func_0201329c(9);
    if (func_02013674()) {
        return;
    }
    if (track == 0) {
        return;
    }
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = track;
    func_0202d1fc(track, 1, 0, -1);
}
