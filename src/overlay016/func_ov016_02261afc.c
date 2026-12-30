#include "game/ov016_shared.h"
#include "game/shared_scene.h"

typedef struct {
    char pad0[0x494];
    u32 unk494_0 : 7;
    u32 unk494_7 : 1;
    u32 unk494_8 : 24;
    char pad498[0x14];
    int unk4ac;
} UnkStruct_02019a88;

extern Ov016Work data_ov016_02269080;
extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_020192f8(void);
extern int func_ov016_02260300(void);
extern int func_0201345c(int id);
extern int func_02013834(void);
extern void func_0202d7fc(int a, int b, int c, int d);
extern int func_0202e214(int, int);

static inline void PlayTrack(int track) {
    gSharedState.unkb68 = gSharedState.mode;
    gSharedState.mode = track;
    func_0202d7fc(track, 1, 0, -1);
}

void func_ov016_02261afc(void) {
    int track = 0;
    int override;

    switch (data_ov016_02269080.unk898) {
    case 0:
        if (func_02019a88()->unk494_7 == 0) {
            track = 2;
        }
        break;
    case 1:
        track = 1;
        break;
    default:
        override = func_020192f8();
        if (override != 0) {
            track = override;
        }
        break;
    }
    func_0201345c(func_ov016_02260300());
    if (track != 0) {
        if (func_02013834() == 0) {
            PlayTrack(track);
        } else if (func_02013834() != 0 && func_02019a88()->unk4ac != 0) {
            PlayTrack(track);
        }
    } else {
        func_0202e214(0x8f00000, 0);
    }
}
