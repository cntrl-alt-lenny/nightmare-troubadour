#include "../game/ov016_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern int func_ov000_021c1738(void);
extern int func_ov000_021c1728(void);
extern Main_020192dc *func_0201911c(void);

void func_ov016_022767c0(void) {
    Ov016Work *work = &data_ov016_022800a0;

    switch (func_ov000_021c1738()) {
    case 1:
        gSharedState.result = 0x32;
        gSharedState.unk038 = func_ov000_021c1728();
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
        gSharedState.unk038 = func_ov000_021c1728();
        work->unk895 = 11;
        return;
    }

    switch ((u32)func_0201911c()->unk4) {
    case 1:
        gSharedState.result = 0x32;
        gSharedState.unk038 = func_0201911c()->unk10;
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
        gSharedState.choice = func_ov000_021c1728();
        work->unk895 = 11;
        return;
    }
}
