#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_ov000_021c1db8(int row, int column);
extern void func_02018a0c(int arg0);

void func_02013218(void) {
    Main_02019a88 *work = func_02019880();
    Main_020192dc *sub = &work->unk3c0;

    sub->unk0 = func_ov000_021c1db8(work->unk4b0 + 1, sub->unk10_8);
    func_02018a0c(1);
}
