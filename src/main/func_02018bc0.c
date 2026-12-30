#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
void func_02018bc0(int count) {
    Main_02019a88 *work = func_02019a88();
    int sum = work->unk480 + count;

    if (sum > 0xffff) {
        work->unk480 = 0xffff;
    } else {
        work->unk480 = sum;
    }
}
