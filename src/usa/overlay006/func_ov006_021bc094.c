#include "../game/ov006_shared.h"
#include "../game/scene2d.h"

typedef unsigned int u32;

extern int func_ov006_021ba854(Ov006_021bb7dc *self, int show);
extern int func_ov006_021ba7a4(Ov006_021bb7dc *self);
extern int func_ov006_021ba6b4(Ov006_021bb7dc *self);
extern int func_ov006_021ba01c(Ov006_021bb7dc *self);
extern int func_ov006_021b9998(Ov006_021bb7dc *self);
extern int func_ov006_021b9918(Ov006_021bb7dc *self);

int func_ov006_021bc094(Ov006_021bb7dc *self) {
    if (self->unkC == 0x3c) {
        func_ov006_021ba854(self, 1);
        func_ov006_021ba7a4(self);
        func_ov006_021ba6b4(self);
        self->unk44 = 1;
        if (self->unk24 == 0) {
            func_ov006_021ba01c(self);
        } else {
            func_ov006_021b9998(self);
        }
        func_ov006_021b9918(self);
        self->unk44 = 0;
    } else if (self->unkC > 0x3c) {
        int x;

        if (self->unkC < 0x3c) {
            x = -0x100;
        } else {
            x = -((0x5a - self->unkC) * 0x100) / 30;
        }
        REG_DB_BG3OFS = (x & 0x1ff) | 0x1e80000;
    }
    return 1;
}
