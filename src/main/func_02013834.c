#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern int func_020138e4(Main_020192dc *a);

int func_02013834(void) {
    Main_020192dc buf;

    func_02019a88();
    func_020138e4(&buf);
    return buf.unk10_8 != 0 || buf.unkc != 0;
}
