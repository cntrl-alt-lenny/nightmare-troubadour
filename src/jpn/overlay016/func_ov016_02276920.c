#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern Main_02019a88 *func_02019880(void);
extern int func_020190f0(void);
extern int func_ov016_02275140(void);
extern void func_02013254(int id);
extern int func_0201362c(void);
extern void *func_0202d1bc(int a, int b, int c, int d);
extern int func_0202de00(u32 id, int frames);

static inline void PlayTrack(int track) {
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = track;
    func_0202d1bc(track, 1, 0, -1);
}

void func_ov016_02276920(void) {
    int track = 0;
    int override;

    switch (data_ov016_0227dec0.unk898) {
    case 0:
        if (func_02019880()->unk494_7 == 0) {
            track = 2;
        }
        break;
    case 1:
        track = 1;
        break;
    default:
        override = func_020190f0();
        if (override != 0) {
            track = override;
        }
        break;
    }
    func_02013254(func_ov016_02275140());
    if (track != 0) {
        if (func_0201362c() == 0) {
            PlayTrack(track);
        } else if (func_0201362c() != 0 && func_02019880()->unk4ac != 0) {
            PlayTrack(track);
        }
    } else {
        func_0202de00(0x8f00000, 0);
    }
}
