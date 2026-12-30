#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_02013724(Main_020192dc *a);

int func_02013674(void) {
    Main_020192dc buf;

    func_020198c8();
    func_02013724(&buf);
    return buf.unk10_8 != 0 || buf.unkc != 0;
}
