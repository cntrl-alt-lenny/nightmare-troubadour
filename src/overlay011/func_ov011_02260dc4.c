#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/ov011_shared.h"

struct SoundEntry;

extern Ov000_02279324 data_ov011_02279324;
extern Ov011_0226d06c data_ov011_0226d06c;
extern Main_02094c60 data_02094c60;

extern int func_02006590(void);
extern int func_ov011_02261bb8(void);
extern void func_ov000_021b6b8c(Ov000_02279324 *bar);
extern void func_ov000_021b6ba0(Ov000_02279324 *bar);
extern int func_ov000_021bb808(int id);
extern int func_ov000_021b6bc8(void *list);
extern void func_ov011_0226111c(void);
extern void func_ov011_022615f0(void);
extern void func_ov011_02261690(void);

void func_ov011_02260dc4(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov000_02279324 *bar = &data_ov011_02279324;
    int total = bar->total;

    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (total != 0 && (data_02094c60.unk46 & 0x2fff)) {
        if (data_02094c60.unk46 & 0x40) {
            if (func_ov011_02261bb8() == 1) {
                func_ov000_021b6b8c(bar);
            }
            if (work->unkc9ea != 0) {
                work->unkc9ea--;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            int count;
            int columns;

            if (func_ov011_02261bb8() == 5) {
                func_ov000_021b6ba0(bar);
            }
            if (work->unkc9ea < total - 1) {
                work->unkc9ea++;
            }
            count = func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8 >= 0x28
                ? 0x28
                : func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8;
            columns = count - (func_ov011_02261bb8() - 1) * 8 >= 8
                ? 8
                : count - (func_ov011_02261bb8() - 1) * 8;
            if (work->unkc9ec_0 > columns - 1) {
                work->unkc9ec_0 = columns - 1;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            int count;
            int columns;

            count = func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8 >= 0x28
                ? 0x28
                : func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8;
            columns = count - (func_ov011_02261bb8() - 1) * 8 >= 8
                ? 8
                : count - (func_ov011_02261bb8() - 1) * 8;
            work->unkc9ec_0++;
            if (columns == work->unkc9ec_0) {
                work->unkc9ec_0 = 0;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            int count;
            int columns;

            count = func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8 >= 0x28
                ? 0x28
                : func_ov000_021bb808(work->unkc9f4_16 - 1) - func_ov000_021b6bc8(bar) * 8;
            columns = count - (func_ov011_02261bb8() - 1) * 8 >= 8
                ? 8
                : count - (func_ov011_02261bb8() - 1) * 8;
            if (work->unkc9ec_0 != 0) {
                work->unkc9ec_0--;
            } else {
                work->unkc9ec_0 = columns - 1;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        func_ov011_0226111c();
        if (data_02094c60.unk44 & 1) {
            work->unkc9ec_16 = 3;
            func_ov011_022615f0();
        }
    }
    if (data_02094c60.unk44 & 0x400) {
        func_ov011_02261690();
    }
}
