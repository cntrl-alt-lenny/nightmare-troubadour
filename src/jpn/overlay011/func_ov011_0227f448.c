#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern u32 func_ov000_021b953c(Ov000Object *self);
extern int func_ov000_021b93e8(Ov000Object *self);
extern u32 func_02006488(void);
extern u32 func_ov000_021b93c0(Ov000Object *self);
extern void func_ov000_021b9554(int arg0);
extern void func_ov011_0227eeec(Ov011_0226a278 *self);
extern void func_ov011_0227c5d0(void);
extern void func_ov011_0227d09c(void);

void func_ov011_0227f448(Ov000Object *self) {
    Ov011_0227b6c8 *ptr = &data_ov011_02290328;
    int touched;

    if (func_ov000_021b953c(self)) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    touched = func_ov000_021b93e8(self) != 0;
    if (touched) {
        if (func_02006488() && func_ov000_021b93c0(self)) {
            func_ov000_021b9554(0);
            ptr->unk1a04.unk370_1 = (u8)self->unkCC;
            ptr->unk1a04.unk370_5 = (u8)((u16)self->unkCC >> 8);
            func_ov011_0227eeec(&ptr->unk1a04);
            func_ov011_0227c5d0();
            func_ov011_0227d09c();
            ptr->unk2334_8 = 1;
        }
    } else {
        func_ov000_021b9554(0);
    }
    self->unkD2_1 = (u8)touched;
}
