#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern Main_02019a88 *func_020198c8(void);
extern int func_02019138(void);
extern int func_ov016_02277320(void);
extern void func_0201329c(int id);
extern int func_02013674(void);
extern void *func_0202d1fc(int a, int b, int c, int d);
extern int func_0202de40(u32 id, int frames);

static inline void PlayTrack(int track) {
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = track;
    func_0202d1fc(track, 1, 0, -1);
}

void func_ov016_02278b00(void) {
    int track = 0;
    int override;

    switch (data_ov016_022800a0.unk898) {
    case 0:
        if (func_020198c8()->unk494_7 == 0) {
            track = 2;
        }
        break;
    case 1:
        track = 1;
        break;
    default:
        override = func_02019138();
        if (override != 0) {
            track = override;
        }
        break;
    }
    func_0201329c(func_ov016_02277320());
    if (track != 0) {
        if (func_02013674() == 0) {
            PlayTrack(track);
        } else if (func_02013674() != 0 && func_020198c8()->unk4ac != 0) {
            PlayTrack(track);
        }
    } else {
        func_0202de40(0x8f00000, 0);
    }
}
