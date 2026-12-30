#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern int func_02019af8(void);
extern unsigned int func_020180a8(Main_020192dc *arg0);
extern void func_02014208(Main_020192dc *arg0);
extern int func_02013e5c(Main_020192dc *a);
extern int func_02013d9c(Main_020192dc *a);

void func_02013cec(Main_020192dc *a) {
    int found;

    func_02019a88();
    func_02019af8();
    func_020180a8(a);
    a->unkc = 0;
    a->unk10_8 = 0;
    a->unk0 = 0;
    a->unk18_2 = -1;
    a->unk18_7 = -1;
    func_02014208(a);
    if (a->unk10_8 != 0) {
        return;
    }
    found = func_02013e5c(a);
    func_02013d9c(a);
    if (found == 0) {
        a->unk18_0 = 1;
    }
}
