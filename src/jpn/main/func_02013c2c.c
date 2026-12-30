#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_ov000_021c1d80(int arg0, int arg1);

int func_02013c2c(void) {
    Main_02019a88 *work = func_02019880();

    work->unk3c0.unk0 = func_ov000_021c1d80(1, 8);
    return 1;
}
