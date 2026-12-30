#include "../game/ov015_shared.h"
#include "../game/scene2d.h"

extern void func_ov015_0227c998(int arg0);
extern void func_ov015_0227c548(void);
extern int func_ov015_0227c4f8(void);
extern void func_ov015_0227d11c(int index);

void func_ov015_0227c2c8(int arg0) {
    Ov015_0226b9c4 *work = &data_ov015_02282834;
    u16 *palette = DB_BG_PALETTE(4);
    int mode = work->unk68_11;
    int next, count, index, step;
    int j;
    u16 first;
    int i;

    switch (mode) {
    case 1:
        if (work->unk68_19 == 0) {
            work->unk68_11 = 0;
        } else {
            work->unk68_19 = (u8)(work->unk68_19 - 1);
        }
        func_ov015_0227c998(arg0);
        break;
    case 2:
        if (work->unk68_19 == 0x40) {
            work->unk68_11 = 0;
        } else {
            work->unk68_19 = (u8)(work->unk68_19 + 1);
        }
        func_ov015_0227c998(arg0);
        break;
    }
    work->unk68_11 = (u8)mode;
    func_ov015_0227c548();
    next = func_ov015_0227c4f8();
    count = work->unk60_0;
    index = work->unk60_8;
    step = work->unk60_4;
    if (index != next) {
        index = next;
        func_ov015_0227d11c(index);
        for (i = 0; i < step; i++) {
            first = palette[1];
            for (j = 1; j < 15; j++) {
                palette[j] = palette[j + 1];
            }
            palette[15] = first;
        }
    }
    if ((count & 3) == 0) {
        first = palette[1];
        for (j = 1; j < 15; j++) {
            palette[j] = palette[j + 1];
        }
        palette[15] = first;
        step++;
    }
    step %= 15;
    work->unk60_0 = count + 1;
    work->unk60_8 = index;
    work->unk60_4 = step;
}
