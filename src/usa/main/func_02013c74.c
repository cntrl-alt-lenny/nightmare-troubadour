#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_ov000_021c1e7c(int arg0, int arg1);

int func_02013c74(void) {
    Main_02019a88 *work = func_020198c8();

    work->unk3c0.unk0 = func_ov000_021c1e7c(1, 8);
    return 1;
}
