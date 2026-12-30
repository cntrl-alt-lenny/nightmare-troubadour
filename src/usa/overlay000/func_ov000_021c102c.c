#include "../game/save.h"
#include "../game/main_shared.h"

extern Main_020192dc *func_0201911c(void);
extern void func_02027be8(int arg0);
extern void func_02027344(int arg0, int arg1);
extern void func_02027390(int arg0, int arg1);
extern void func_02007540(int arg0, int arg1);
extern void func_020075b4(int arg0, int arg1);
extern void func_02027a2c(void);
extern void func_020185c0(int arg0);

int func_ov000_021c102c(void) {
    int slot = func_0201911c()->unk10_24;
    int id;
    int other;

    func_02027be8(gSave.language);
    func_02027344(func_0201911c()->unk14, 1);
    func_02027390(func_0201911c()->unk16, 1);
    id = func_0201911c()->unk16;
    other = func_0201911c()->unk14;
    switch (id) {
    case 0x10f7:
    case 0x1386:
    case 0x1387:
    case 0x1388:
        func_02007540(slot, id);
        func_020075b4(slot, other);
        break;
    }
    func_02027a2c();
    func_020185c0(slot);
    return 1;
}
