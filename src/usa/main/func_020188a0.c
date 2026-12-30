#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_020188a0(int a, int b, int c) {
    Main_02019a88 *work = func_020198c8();
    u8 *p = work->entries[a - 1].unk14;
    int total = p[b] + c;

    if (total > 0xff) {
        p[b] = 0xff;
    } else if (total < 0) {
        p[b] = 0;
    } else {
        p[b] = total;
    }
}
