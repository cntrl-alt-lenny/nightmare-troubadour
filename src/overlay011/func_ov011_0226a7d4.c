#include "game/ov000_object.h"
#include "game/ov011_shared.h"

extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern u32 func_ov000_021bb6e8(Ov000Object *self);
extern int func_ov000_021bb594(Ov000Object *self);
extern int func_02006590(void);
extern u32 func_ov000_021bb56c(Ov000Object *self);
extern void func_ov000_021bb700(int arg0);
extern void func_ov011_0226a278(Ov011_0226a278 *self);
extern void func_ov011_022677c0(void);
extern void func_ov011_02268360(void);

void func_ov011_0226a7d4(Ov000Object *self) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    int touched;

    if (func_ov000_021bb6e8(self)) {
        return;
    }
    if (!Ov000_IsFadeOver()) {
        return;
    }
    touched = func_ov000_021bb594(self) != 0;
    if (touched) {
        if (func_02006590() && func_ov000_021bb56c(self)) {
            func_ov000_021bb700(0);
            ptr->unk1a04.unk370_1 = (u8)self->unkCC;
            ptr->unk1a04.unk370_5 = (u8)((u16)self->unkCC >> 8);
            func_ov011_0226a278(&ptr->unk1a04);
            func_ov011_022677c0();
            func_ov011_02268360();
            ptr->unk2334_8 = 1;
        }
    } else {
        func_ov000_021bb700(0);
    }
    self->unkD2_1 = (u8)touched;
}
