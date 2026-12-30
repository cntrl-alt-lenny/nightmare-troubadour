#include "game/ov005_shared.h"
#include "game/script_player.h"

extern Ov005_021c0ef4 data_ov005_021c0ef4;
extern int func_ov005_021bf4cc(Ov005_021bf1e8 *self);
extern int func_0201f454(Ov005_021bf1e8 *self);
extern int func_0201edf0(Script *script);
extern int func_ov005_021bf3d8(Ov005_021bf1e8 *self);
extern int func_ov005_021bf1e8(Ov005_021bf1e8 *self);
extern int func_ov005_021bfd54(Ov005_021c0ef4 *self, int arg1, int arg2);
extern int func_020202fc(int, int);

int func_ov005_021bf6ec(Ov005_021bf1e8 *self) {
    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov005_021bf4cc(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (func_0201f454(self) == 0) {
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        if (func_0201edf0(self->script) == 0) {
            self->script = 0;
            self->unk4 = 4;
            self->unk8 = 0;
        } else {
            func_ov005_021bf3d8(self);
            if (self->unk384 != 0) {
                self->unk4 = 3;
                self->unk8 = 0;
            }
        }
        break;
    case 3:
        func_ov005_021bf1e8(self);
        if (self->unk8 >= 8) {
            func_ov005_021bfd54(&data_ov005_021c0ef4, self->unk378, 0);
            self->unk384 = 0;
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 4:
        self->unk4 = 5;
        self->unk8 = 0;
    case 5:
        return 0;
    }
    func_020202fc(6, self->unk4);
    self->unk8++;
    return 1;
}
