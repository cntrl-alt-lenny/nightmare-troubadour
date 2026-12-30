#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_02013b2c(Main_020192dc *a);

int func_020136c4(Main_020192dc *a) {
    Main_02019a88 *work = func_020198c8();

    Copy32(&work->unk3c0, a, sizeof(*a));
    work->unk488_0 = 1;
    func_02013b2c(a);
    work->unk488_0 = 0;
    return a->unk10_8;
}
