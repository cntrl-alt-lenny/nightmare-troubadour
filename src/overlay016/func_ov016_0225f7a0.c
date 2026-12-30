#include "game/ov016_shared.h"
#include "game/shared_scene.h"
#include "game/main_shared.h"

typedef struct {
    char pad0[4];
    unsigned int unk4;
    char pad8[8];
    unsigned char unk10;
} Struct_020192dc;

extern Ov016Work data_ov016_02269080;
extern int func_ov000_021c384c(void);
extern int func_ov000_021c383c(void);
extern Main_020192dc *func_020192dc(void);

void func_ov016_0225f7a0(void) {
    Ov016Work *work = &data_ov016_02269080;

    switch (func_ov000_021c384c()) {
    case 1:
        gSharedState.extraFrames = 0x32;
        gSharedState.frame = func_ov000_021c383c();
        return;
    case 0x100:
        gSharedState.extraFrames = 0x33;
        return;
    case 0x200:
        work->unk890 = 0;
        gSharedState.extraFrames = 0x34;
        work->unk895 = 11;
        return;
    case 0x1000:
        work->unk890 = 0;
        gSharedState.extraFrames = 0x36;
        work->unk895 = 11;
        return;
    case 0x80:
        gSharedState.extraFrames = 0x14;
        gSharedState.frame = func_ov000_021c383c();
        work->unk895 = 11;
        return;
    }

    switch (((Struct_020192dc *)func_020192dc())->unk4) {
    case 1:
        gSharedState.extraFrames = 0x32;
        gSharedState.frame = ((Struct_020192dc *)func_020192dc())->unk10;
        return;
    case 0x100:
        gSharedState.extraFrames = 0x33;
        return;
    case 0x200:
        work->unk890 = 0;
        gSharedState.extraFrames = 0x34;
        work->unk895 = 11;
        return;
    case 0x1000:
        work->unk890 = 0;
        gSharedState.extraFrames = 0x36;
        work->unk895 = 11;
        return;
    case 0x80:
        gSharedState.extraFrames = 0x14;
        gSharedState.version = func_ov000_021c383c();
        work->unk895 = 11;
        return;
    }
}
