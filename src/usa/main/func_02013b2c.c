#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_02019938(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);
extern void func_02014048(Main_020192dc *arg0);
extern int func_02013c9c(Main_020192dc *a);
extern int func_02013bdc(Main_020192dc *a);

void func_02013b2c(Main_020192dc *a) {
    int found;

    func_020198c8();
    func_02019938();
    func_02017ee8(a);
    a->unkc = 0;
    a->unk10_8 = 0;
    a->unk0 = 0;
    a->unk18_2 = 31;
    a->unk18_7 = 31;
    func_02014048(a);
    if (a->unk10_8 != 0) {
        return;
    }
    found = func_02013c9c(a);
    func_02013bdc(a);
    if (found == 0) {
        a->unk18_0 = 1;
    }
}
