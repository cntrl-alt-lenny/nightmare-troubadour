#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern int func_ov000_021c3fe0(int row, int column);
extern void func_02018c14(int arg0);

void func_02013420(void) {
    Main_02019a88 *work = func_02019a88();
    Main_020192dc *sub = &work->unk3c0;

    sub->unk0 = func_ov000_021c3fe0(work->unk4b0 + 1, sub->unk10_8);
    func_02018c14(1);
}
