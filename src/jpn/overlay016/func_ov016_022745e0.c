#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern int func_ov000_021c163c(void);
extern int func_ov000_021c162c(void);
extern Main_020192dc *func_020190d4(void);

void func_ov016_022745e0(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    switch (func_ov000_021c163c()) {
    case 1:
        gSharedState.result = 0x32;
        gSharedState.unk038 = func_ov000_021c162c();
        return;
    case 0x100:
        gSharedState.result = 0x33;
        return;
    case 0x200:
        work->unk890 = 0;
        gSharedState.result = 0x34;
        work->unk895 = 11;
        return;
    case 0x1000:
        work->unk890 = 0;
        gSharedState.result = 0x36;
        work->unk895 = 11;
        return;
    case 0x80:
        gSharedState.result = 0x14;
        gSharedState.unk038 = func_ov000_021c162c();
        work->unk895 = 11;
        return;
    }

    switch ((u32)func_020190d4()->unk4) {
    case 1:
        gSharedState.result = 0x32;
        gSharedState.unk038 = func_020190d4()->unk10;
        return;
    case 0x100:
        gSharedState.result = 0x33;
        return;
    case 0x200:
        work->unk890 = 0;
        gSharedState.result = 0x34;
        work->unk895 = 11;
        return;
    case 0x1000:
        work->unk890 = 0;
        gSharedState.result = 0x36;
        work->unk895 = 11;
        return;
    case 0x80:
        gSharedState.result = 0x14;
        gSharedState.choice = func_ov000_021c162c();
        work->unk895 = 11;
        return;
    }
}
