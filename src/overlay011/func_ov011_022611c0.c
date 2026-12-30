#include "game/ov011_work.h"
#include "game/main_shared.h"
#include "game/ov011_shared.h"

struct SoundEntry;

extern Ov011_0226d06c data_ov011_0226d06c;
extern Main_02094c60 data_02094c60;

extern void func_ov011_02261b54(void);
extern void func_ov011_02261b80(void);
extern int func_ov011_02264ba4(int from, int index, int to);
extern void func_ov011_02264cec(void);
extern void func_ov011_022618a8(void);

void func_ov011_022611c0(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    if (Touch_IsHeld()) {
        work->unkc9ec_16 = 0;
        func_ov011_02261b54();
        Sound_PlayEffect(0x46, -1, 0, 1);
    } else if (data_02094c60.unk44 & 1) {
        work->unkc9ec_16 = 0;
        func_ov011_02261b54();
        if (func_ov011_02264ba4(work->unkc9f4_16 - 1, work->unkc9ea, work->unkc9ec_24 - 1)) {
            func_ov011_02264cec();
            Sound_PlayEffect(0x33, -1, 0, 1);
        } else {
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
    } else if (data_02094c60.unk44 & 2) {
        work->unkc9ec_16 = 0;
        func_ov011_02261b54();
        Sound_PlayEffect(0x46, -1, 0, 1);
    } else if (data_ov011_0226c2e4.unkd40 == 0) {
        if (data_02094c60.unk46 & 0x40) {
            int index = work->unkc9ec_24 - 1;

            if (index == 0) {
                index = 3;
            }
            while (index == work->unkc9f4_16) {
                if (index > 1) {
                    index--;
                } else {
                    index = 3;
                }
            }
            work->unkc9ec_24 = index;
            func_ov011_02261b80();
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            int index = work->unkc9ec_24 + 1;

            if (index == 4) {
                index = 1;
            }
            while (index == work->unkc9f4_16) {
                if (index < 3) {
                    index++;
                } else {
                    index = 1;
                }
            }
            work->unkc9ec_24 = index;
            func_ov011_02261b80();
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
    }
    func_ov011_022618a8();
}
