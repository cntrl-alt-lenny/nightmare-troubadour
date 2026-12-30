#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02018a00(int count) {
    Main_02019a88 *work = func_020198c8();
    int sum = work->unk480 + count;

    if (sum > 0xffff) {
        work->unk480 = 0xffff;
    } else {
        work->unk480 = sum;
    }
}
