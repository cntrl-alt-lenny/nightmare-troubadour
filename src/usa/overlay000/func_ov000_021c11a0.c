#include "../game/save.h"

extern void func_02027be8(int arg0);
extern void func_02027390(int arg0, int arg1);
extern void func_020075b4(int arg0, int arg1);
extern void func_02027a2c(void);

int func_ov000_021c11a0(int *args) {
    func_02027be8(gSave.language);
    if (args[1] == 0x1386) {
        func_020075b4(1, 0x1387);
        func_020075b4(8, 0x1388);
    } else if (args[1] == 0x1387) {
        func_020075b4(1, 0x1386);
        func_020075b4(8, 0x1388);
    }
    func_02027390(args[1], 1);
    func_02027a2c();
    return 1;
}
