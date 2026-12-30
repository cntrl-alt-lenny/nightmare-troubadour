#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern u32 func_ov000_021b963c(Ov000Object *self);
extern int func_ov000_021b94e8(Ov000Object *self);
extern u32 func_020064b8(void);
extern u32 func_ov000_021b94c0(Ov000Object *self);
extern void func_ov000_021b9654(int arg0);
extern void func_ov011_022810cc(Ov011_0226a278 *self);
extern void func_ov011_0227e7b0(void);
extern void func_ov011_0227f27c(void);

void func_ov011_02281628(Ov000Object *self) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    int touched;

    if (func_ov000_021b963c(self)) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    touched = func_ov000_021b94e8(self) != 0;
    if (touched) {
        if (func_020064b8() && func_ov000_021b94c0(self)) {
            func_ov000_021b9654(0);
            ptr->unk1a04.unk370_1 = (u8)self->unkCC;
            ptr->unk1a04.unk370_5 = (u8)((u16)self->unkCC >> 8);
            func_ov011_022810cc(&ptr->unk1a04);
            func_ov011_0227e7b0();
            func_ov011_0227f27c();
            ptr->unk2334_8 = 1;
        }
    } else {
        func_ov000_021b9654(0);
    }
    self->unkD2_1 = (u8)touched;
}
