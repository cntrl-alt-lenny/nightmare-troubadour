#include "game/ov011_shared.h"

extern int func_ov000_021b6458(Ov000Button *self);
extern void func_ov000_021b643c(Ov000Button *item);
extern int func_ov000_021bc9f4(int arg0);

int func_ov011_0226afc0(void) {
    u32 i;
    Ov011_0227da00 *ptr = &data_ov011_0227da00;

    for (i = 0; i < 5; i++) {
        Ov000Button *item = &ptr->unk648[i];

        if (func_ov000_021b6458((Ov000Button *)item)) {
            func_ov000_021b643c((Ov000Button *)item);
            ptr->unkbfc_0 = item->id;
            if (i == 0 && func_ov000_021bc9f4(1) + func_ov000_021bc9f4(2) == 0) {
                Sound_PlayEffect(0x46, -1, 0, 1);
                return 0;
            }
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return 1;
        }
    }
    return 0;
}
