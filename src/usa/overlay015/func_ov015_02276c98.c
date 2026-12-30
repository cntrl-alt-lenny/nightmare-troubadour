#include "../game/ov015_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern int func_ov000_021c1738(void);
extern int func_ov000_021c1728(void);
extern Main_020192dc *func_0201911c(void);
extern void func_ov015_022774d0(int value);
extern int func_ov015_0227b708(void);
extern void func_ov015_02277294(int id);
extern void func_ov015_0227870c(int value);
extern void func_02018c58(int id, int x, int y);

void func_ov015_02276c98(void) {
    Ov015Work *work = &data_ov015_02281348;

    switch (func_ov000_021c1738()) {
    case 1:
        func_ov015_022774d0(6);
        gSharedState.result = func_ov000_021c1728();
        break;
    case 2:
        func_ov015_022774d0(8);
        break;
    case 8:
        func_ov015_022774d0(6);
        gSharedState.choice = 1;
        gSharedState.result = -1;
        break;
    case 0x10:
        func_ov015_022774d0(6);
        gSharedState.choice = 2;
        gSharedState.result = -1;
        break;
    case 0x80:
        func_ov015_022774d0(6);
        gSharedState.choice = 3;
        gSharedState.result = -1;
        break;
    case 0x20:
        func_ov015_022774d0(6);
        gSharedState.choice = 4;
        gSharedState.result = -1;
        break;
    case 0x40:
        func_ov015_022774d0(6);
        gSharedState.choice = 5;
        gSharedState.result = -1;
        break;
    case 0x400:
        func_ov015_022774d0(6);
        gSharedState.choice = 10;
        gSharedState.result = -1;
        break;
    case 0x800:
        func_ov015_022774d0(6);
        gSharedState.choice = 11;
        gSharedState.result = -1;
        break;
    default:
        switch ((u32)func_0201911c()->unk4) {
        case 1:
            func_ov015_022774d0(6);
            gSharedState.result = func_0201911c()->unk10;
            break;
        case 2:
            func_ov015_022774d0(8);
            break;
        case 8:
            func_ov015_022774d0(6);
            gSharedState.choice = 1;
            gSharedState.result = -1;
            break;
        case 0x10:
            func_ov015_022774d0(6);
            gSharedState.choice = 2;
            gSharedState.result = -1;
            break;
        case 0x20:
            func_ov015_022774d0(6);
            gSharedState.choice = 4;
            gSharedState.result = -1;
            break;
        case 0x40:
            func_ov015_022774d0(6);
            gSharedState.choice = 5;
            gSharedState.result = -1;
            break;
        case 0x400:
            func_ov015_022774d0(6);
            gSharedState.choice = 10;
            gSharedState.result = -1;
            break;
        case 0x800:
            func_ov015_022774d0(6);
            gSharedState.choice = 11;
            gSharedState.result = -1;
            break;
        default:
            func_ov015_02277294(func_ov015_0227b708());
            func_ov015_0227870c(7);
            break;
        }
        break;
    }
    func_02018c58(0, work->unk1450, work->unk1454);
}
