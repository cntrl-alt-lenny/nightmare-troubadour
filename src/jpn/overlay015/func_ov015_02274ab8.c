#include "../game/ov015_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

extern int func_ov000_021c163c(void);
extern int func_ov000_021c162c(void);
extern Main_020192dc *func_020190d4(void);
extern void func_ov015_022752f0(int value);
extern int func_ov015_02279528(void);
extern void func_ov015_022750b4(int id);
extern void func_ov015_0227652c(int value);
extern void func_02018c10(int id, int x, int y);

void func_ov015_02274ab8(void) {
    Ov015Work *work = &data_ov015_0227f108;

    switch (func_ov000_021c163c()) {
    case 1:
        func_ov015_022752f0(6);
        gSharedState.result = func_ov000_021c162c();
        break;
    case 2:
        func_ov015_022752f0(8);
        break;
    case 8:
        func_ov015_022752f0(6);
        gSharedState.choice = 1;
        gSharedState.result = -1;
        break;
    case 0x10:
        func_ov015_022752f0(6);
        gSharedState.choice = 2;
        gSharedState.result = -1;
        break;
    case 0x80:
        func_ov015_022752f0(6);
        gSharedState.choice = 3;
        gSharedState.result = -1;
        break;
    case 0x20:
        func_ov015_022752f0(6);
        gSharedState.choice = 4;
        gSharedState.result = -1;
        break;
    case 0x40:
        func_ov015_022752f0(6);
        gSharedState.choice = 5;
        gSharedState.result = -1;
        break;
    case 0x400:
        func_ov015_022752f0(6);
        gSharedState.choice = 10;
        gSharedState.result = -1;
        break;
    case 0x800:
        func_ov015_022752f0(6);
        gSharedState.choice = 11;
        gSharedState.result = -1;
        break;
    default:
        switch ((u32)func_020190d4()->unk4) {
        case 1:
            func_ov015_022752f0(6);
            gSharedState.result = func_020190d4()->unk10;
            break;
        case 2:
            func_ov015_022752f0(8);
            break;
        case 8:
            func_ov015_022752f0(6);
            gSharedState.choice = 1;
            gSharedState.result = -1;
            break;
        case 0x10:
            func_ov015_022752f0(6);
            gSharedState.choice = 2;
            gSharedState.result = -1;
            break;
        case 0x20:
            func_ov015_022752f0(6);
            gSharedState.choice = 4;
            gSharedState.result = -1;
            break;
        case 0x40:
            func_ov015_022752f0(6);
            gSharedState.choice = 5;
            gSharedState.result = -1;
            break;
        case 0x400:
            func_ov015_022752f0(6);
            gSharedState.choice = 10;
            gSharedState.result = -1;
            break;
        case 0x800:
            func_ov015_022752f0(6);
            gSharedState.choice = 11;
            gSharedState.result = -1;
            break;
        default:
            func_ov015_022750b4(func_ov015_02279528());
            func_ov015_0227652c(7);
            break;
        }
        break;
    }
    func_02018c10(0, work->unk1450, work->unk1454);
}
