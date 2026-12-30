#include "game/ov005_shared.h"

extern int func_ov005_021bed7c(Ov005_021c0a94 *self);
extern int func_ov005_021bec60(Ov005_021c0a94 *self);
extern int func_ov005_021bebb4(Ov005_021c0a94 *self);

int func_ov005_021bf088(Ov005_021c0a94 *self) {
    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (Script_GetSharedValue(0) & 2) {
            func_ov005_021bed7c(self);
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        func_ov005_021bec60(self);
        if (!(Script_GetSharedValue(0) & 2)) {
            func_ov005_021bebb4(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 3:
        self->unk4 = 4;
        self->unk8 = 0;
    case 4:
        return 0;
    }
    self->unk8++;
    return 1;
}
