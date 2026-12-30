#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_02013ae4(Main_020192dc *a);

int func_020136dc(Main_020192dc *a) {
    Main_02019a88 *work = func_02019880();

    Copy32(&work->unk3c0, a, sizeof(*a));
    work->unk488_0 = 1;
    func_02013ae4(a);
    work->unk488_0 = 0;
    if (a->unk10_8 != 0 || a->unkc != 0) {
        return 1;
    }
    return 0;
}
