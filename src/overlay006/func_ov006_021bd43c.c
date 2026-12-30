#include "game/ov006_shared.h"

extern Ov006_021c03f4 data_ov006_021c03f4;

extern int func_ov006_021bed94(Ov006_021c03f4 *self, int arg1);

int func_ov006_021bd43c(Ov006_021bb7dc *self, int arg1) {
    int mode;

    if (arg1 != 0) {
        if (self->unk24 == 0) {
            mode = self->unk5C != 0 ? 3 : 1;
        } else {
            mode = self->unk14 == 0 ? 6 : 5;
        }
    } else if (self->unk24 == 0) {
        if (self->unk5C != 0 && self->unk64 == 0) {
            mode = 3;
        } else {
            mode = 1;
        }
    } else {
        if (self->unk60 != 0 && self->unk68 == 0) {
            mode = 4;
        } else {
            mode = 2;
        }
    }
    func_ov006_021bed94(&data_ov006_021c03f4, mode);
    if (mode == 3) {
        self->unk64 = 1;
    } else if (mode == 4) {
        self->unk68 = 1;
    }
    return 1;
}
