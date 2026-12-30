#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_020198f0(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern void func_02014000(Main_020192dc *arg0);
extern int func_02013c54(Main_020192dc *a);
extern int func_02013b94(Main_020192dc *a);

void func_02013ae4(Main_020192dc *a) {
    int found;

    func_02019880();
    func_020198f0();
    func_02017ea0(a);
    a->unkc = 0;
    a->unk10_8 = 0;
    a->unk0 = 0;
    a->unk18_2 = -1;
    a->unk18_7 = -1;
    func_02014000(a);
    if (a->unk10_8 != 0) {
        return;
    }
    found = func_02013c54(a);
    func_02013b94(a);
    if (found == 0) {
        a->unk18_0 = 1;
    }
}
