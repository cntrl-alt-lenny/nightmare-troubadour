#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern unsigned char func_02018ba4(void);
extern unsigned int func_020180a8(Main_020192dc *arg0);

int func_02013d9c(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();
    int kind;

    if (arg0->unk10_8 == 0 && work->unk4ac == 0 && func_02018ba4() == 0xff && work->unk494_19 == 0) {
        kind = func_020180a8(arg0);
        if (kind == 2 || kind == 9 || kind == 11) {
            arg0->unkc |= 0x40000;
            return 1;
        }
    }
    return 0;
}
