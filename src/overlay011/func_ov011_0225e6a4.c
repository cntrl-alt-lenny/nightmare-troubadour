#include "game/main_shared.h"
#include "game/ov011_shared.h"
#include "game/ov011_work.h"

struct SoundEntry;
extern int func_02006590(void);
extern void func_ov011_0225f7e4(Ov000Object *objs);
extern int func_ov011_0226052c(void);
extern u32 func_ov011_0226ac84(void);
extern void func_ov011_0225f818(Ov011ObjectGroup *group);
extern void func_ov011_0225f914(int value);
extern int func_ov011_0225f648(void);
extern void func_ov011_02266298(int index);

void func_ov011_0225e6a4(void)
{
    Ov011Work *work = &data_ov011_0226c2e4;

    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (Touch_IsHeld() || func_02006590()) {
        work->unkd44 = 1;
        work->unkd44_8 = -1;
        func_ov011_0225f7e4(work->unk9b8.unk0);
        return;
    }
    if (!func_ov011_0226052c()) {
        return;
    }
    if (func_ov011_0226ac84()) {
        return;
    }
    if (data_ov011_0227da00.unkc00_16) {
        return;
    }
    switch (work->unkd44) {
    case 1:
        if (data_02094c60.unk44 & 0x800) {
            work->unkd44 = 2;
            work->unkd44_8 = 0;
            func_ov011_0225f818(&work->unk9b8);
            func_ov011_0225f914(work->unkd44_8);
            Sound_PlayEffect(0x3a, -1, 0, 1);
        } else if (data_02094c60.unk44 & 2) {
            if (func_ov011_0225f648()) {
                func_ov011_02266298(3);
            } else {
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
        }
        return;
    case 2:
        if (data_02094c60.unk44 & 0x10) {
            work->unkd44_8++;
            if (data_ov011_0226c2e4.unkd40 != 0 && work->unkd44_8 == 2) {
                work->unkd44_8++;
            }
            work->unkd44_8 %= 4;
            func_ov011_0225f914(work->unkd44_8);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 0x20) {
            if (work->unkd44_8-- == 0) {
                work->unkd44_8 = 3;
            }
            if (data_ov011_0226c2e4.unkd40 != 0 && work->unkd44_8 == 2) {
                work->unkd44_8--;
            }
            func_ov011_0225f914(work->unkd44_8);
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk44 & 1) {
            if (work->unkd44_8 == 3) {
                if (!func_ov011_0225f648()) {
                    Sound_PlayEffect(0x46, -1, 0, 1);
                    return;
                }
            } else {
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            func_ov011_02266298(work->unkd44_8);
            work->unkd44 = 3;
            work->unkd44_8 = -1;
            func_ov011_0225f7e4(work->unk9b8.unk0);
        } else if (data_02094c60.unk44 & 2) {
            work->unkd44 = 3;
            work->unkd44_8 = -1;
            func_ov011_0225f7e4(work->unk9b8.unk0);
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
        return;
    }
}
