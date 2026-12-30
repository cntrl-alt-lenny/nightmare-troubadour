#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned char func_0201899c(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);

int func_02013b94(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();
    int kind;

    if (arg0->unk10_8 == 0 && work->unk4ac == 0 && func_0201899c() == 0xff && work->unk494_19 == 0) {
        kind = func_02017ea0(arg0);
        if (kind == 2 || kind == 9 || kind == 11) {
            arg0->unkc |= 0x40000;
            return 1;
        }
    }
    return 0;
}
