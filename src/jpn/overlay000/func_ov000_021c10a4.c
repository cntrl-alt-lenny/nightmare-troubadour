#include "../game/save.h"

extern void func_02027ba0(int arg0);
extern void func_02027348(int arg0, int arg1);
extern void func_02007584(int arg0, int arg1);
extern void func_020279e4(void);

int func_ov000_021c10a4(int *args) {
    func_02027ba0(gSave.language);
    if (args[1] == 0x1386) {
        func_02007584(1, 0x1387);
        func_02007584(8, 0x1388);
    } else if (args[1] == 0x1387) {
        func_02007584(1, 0x1386);
        func_02007584(8, 0x1388);
    }
    func_02027348(args[1], 1);
    func_020279e4();
    return 1;
}
