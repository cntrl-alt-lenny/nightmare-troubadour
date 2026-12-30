#include "game/main_shared.h"
#include "game/ov011_shared.h"

struct SoundEntry;
extern int func_ov011_0226a674(void);
extern void func_ov011_0226a278(Ov011_0226a278 *self);
extern void func_ov011_022677c0(void);
extern void func_ov011_02268360(void);
extern void func_ov011_022673e0(void);
extern void func_ov011_02266ff8(void);
extern int func_02006590(void);
extern int func_ov011_022670ec(void);
extern void func_ov011_02269ea0(Ov011_0226a278 *self);
extern void func_ov011_0226700c(void);
extern void func_ov011_02267094(void);
extern void func_ov011_0226ac9c(void);

void func_ov011_02266c0c(void) {
    Ov011_0227b6c8 *work = &data_ov011_0227b6c8;
    int previous;

    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (func_ov011_0226a674()) {
        func_ov011_0226a278(&work->unk1a04);
        func_ov011_022677c0();
        func_ov011_02268360();
        func_ov011_022673e0();
        if (work->unk1a04.unk370_1 == 1 && work->unk1a04.unk370_5 == 0) {
            func_ov011_02266ff8();
        }
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (work->unk2334_8) {
        func_ov011_022673e0();
        work->unk2334_8 = 0;
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (Touch_IsHeld() || func_02006590()) {
        switch (work->unk2330_0) {
        case 5:
            return;
        case 6:
            break;
        default:
            return;
        }
        previous = work->unk1a04.unk370_9;
        if (Touch_IsPressed()) {
            if (func_ov011_022670ec()) {
                if (work->unk1a04.unk370_9 != 0 && previous != work->unk1a04.unk370_9) {
                    func_ov011_02269ea0(&work->unk1a04);
                    func_ov011_022677c0();
                    func_ov011_02268360();
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                }
            } else {
                func_ov011_0226700c();
                func_ov011_022677c0();
                func_ov011_02268360();
                Sound_PlayEffect(0x46, -1, 0, 1);
            }
        }
        if (!func_02006590()) {
            return;
        }
        if (!func_ov011_022670ec()) {
            return;
        }
        if (previous != work->unk1a04.unk370_9) {
            func_ov011_02269ea0(&work->unk1a04);
            func_ov011_022677c0();
            func_ov011_02268360();
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (work->unk1a04.unk370_9 == 0) {
            func_ov011_0226700c();
            func_ov011_022677c0();
            Sound_PlayEffect(0x46, -1, 0, 1);
        } else {
            func_ov011_02269ea0(&work->unk1a04);
            func_ov011_022677c0();
            func_ov011_02268360();
            func_ov011_02267094();
            Sound_PlayEffect(0x3a, -1, 0, 1);
        }
        return;
    }
    switch (work->unk2330_0) {
    case 5:
        if (data_02094c60.unk44 & 1) {
            func_ov011_022677c0();
            func_ov011_022673e0();
            if (work->unk1a04.unk370_1 == 1 && work->unk1a04.unk370_5 == 0) {
                func_ov011_02266ff8();
            }
            Sound_PlayEffect(0x3a, -1, 0, 1);
        } else if (data_02094c60.unk44 & 2) {
            func_ov011_0226ac9c();
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
        return;
    case 6:
        if (data_02094c60.unk44 & 1) {
            if (work->unk1a04.unk370_9 == 0) {
                func_ov011_0226700c();
                func_ov011_022677c0();
                Sound_PlayEffect(0x46, -1, 0, 1);
            } else {
                func_ov011_02267094();
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            func_ov011_02268360();
        } else if (data_02094c60.unk44 & 2) {
            func_ov011_0226700c();
            func_ov011_022677c0();
            func_ov011_02268360();
            Sound_PlayEffect(0x46, -1, 0, 1);
        }
        return;
    }
}
