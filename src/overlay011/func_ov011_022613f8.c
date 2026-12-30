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
extern void func_ov000_021b6b54(Ov000_02279324 *bar);
extern void func_ov000_021b6b34(Ov000_02279324 *bar);
extern void func_ov011_0226173c(void);
extern void func_ov011_022615f0(void);
extern void func_ov011_02261690(void);

void func_ov011_022613f8(void) {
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
            int last = total < 4 ? total : 4;

            if (last == func_ov011_02261bb8()) {
                func_ov000_021b6ba0(bar);
            }
            if (work->unkc9ea < total - 1) {
                work->unkc9ea++;
            }
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            work->unkc9ea += 4;
            if (work->unkc9ea > total - 1) {
                work->unkc9ea = total - 1;
            }
            func_ov000_021b6b54(bar);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            if (work->unkc9ea >= 4) {
                work->unkc9ea -= 4;
            } else {
                work->unkc9ea = 0;
            }
            func_ov000_021b6b34(bar);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        func_ov011_0226173c();
        if (data_02094c60.unk44 & 1) {
            work->unkc9ec_16 = 1;
            func_ov011_022615f0();
        }
    }
    if (data_02094c60.unk44 & 0x400) {
        func_ov011_02261690();
    }
}
