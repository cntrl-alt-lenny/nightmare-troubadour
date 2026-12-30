#include "game/ov011_shared.h"

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;

extern int func_ov000_021bc994(int id);
extern int func_ov000_021b6bc8(void *);
extern int func_02006590(void);
extern u32 func_ov011_02263088(void);
extern u32 func_ov011_02263070(void);
extern int func_ov000_021bcdf0(int id, int index);
extern int func_ov011_02264ba4(int from, int index, int to);
extern int func_ov000_021bc7e0(int arg0, int arg1);
extern void func_ov011_02264cec(void);

void func_ov011_02260850(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int x;
    int y;

    if (Touch_IsHeld()) {
        int row;
        int count;
        int index;

        Touch_GetPoint(&x, &y);
        if (x < work->unkc9d8) {
            return;
        }
        if (x >= work->unkc9d8 + 0xc0) {
            return;
        }
        if (y < work->unkc9dc) {
            return;
        }
        if (y >= work->unkc9dc + 0x90) {
            return;
        }
        if (!Touch_IsPressed()) {
            return;
        }
        row = (y - work->unkc9dc) / 0x24 + 1;
        count = func_ov000_021bc994(work->unkc9f4_16 - 1);
        if (count < row + func_ov000_021b6bc8(work->unkc2b8)) {
            return;
        }
        work->unkc9e4_0 = 1;
        work->unkc9e4_1 = row;
        work->unkc9e4_5 = work->unkc9d8 - x;
        work->unkc9e8 = work->unkc9dc + (work->unkc9e4_1 - 1) * 0x24 - y;
        index = func_ov000_021b6bc8(work->unkc2b8) + work->unkc9e4_1 - 1;
        if (work->unkc9ea != index) {
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        work->unkc9ea = index;
    } else {
        int to;
        int from;
        int index;
        int card;
        void *list;

        if (!func_02006590()) {
            return;
        }
        if (!work->unkc9e4_0) {
            return;
        }
        to = func_ov011_02263088() - 1;
        from = func_ov011_02263070() - 1;
        work->unkc9e4_0 = 0;
        if (to == -1) {
            return;
        }
        if (to == from) {
            return;
        }
        if (work->unkc9f4_22 == 0) {
            return;
        }
        list = work->unkc2b8;
        if (to == -1) {
            return;
        }
        if (from == to) {
            return;
        }
        index = work->unkc9e4_1 - 1 + func_ov000_021b6bc8(list);
        card = func_ov000_021bcdf0(from, index);
        if (func_ov011_02264ba4(from, index, to)) {
            func_ov000_021bc7e0(from, card);
            func_ov011_02264cec();
            Sound_PlayEffect(0x33, -1, 0, 1);
        } else {
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
    }
}
