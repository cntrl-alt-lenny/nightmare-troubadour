#include "../game/save.h"
#include "../game/main_shared.h"

extern Main_020192dc *func_020190d4(void);
extern void func_02027ba0(int arg0);
extern void func_020272fc(int arg0, int arg1);
extern void func_02027348(int arg0, int arg1);
extern void func_02007510(int arg0, int arg1);
extern void func_02007584(int arg0, int arg1);
extern void func_020279e4(void);
extern void func_02018578(int arg0);

int func_ov000_021c0f30(void) {
    int slot = func_020190d4()->unk10_24;
    int id;
    int other;

    func_02027ba0(gSave.language);
    func_020272fc(func_020190d4()->unk14, 1);
    func_02027348(func_020190d4()->unk16, 1);
    id = func_020190d4()->unk16;
    other = func_020190d4()->unk14;
    switch (id) {
    case 0x10f7:
    case 0x1386:
    case 0x1387:
    case 0x1388:
        func_02007510(slot, id);
        func_02007584(slot, other);
        break;
    }
    func_020279e4();
    func_02018578(slot);
    return 1;
}
