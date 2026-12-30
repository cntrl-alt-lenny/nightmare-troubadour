#include "../game/ov005_shared.h"
#include "../game/script_player.h"

extern int func_ov005_021bd1d0(Ov005_021bf1e8 *self);
extern int func_0201f264(void);
extern int func_ov005_021bd0dc(Ov005_021bf1e8 *self);
extern int func_ov005_021bceec(Ov005_021bf1e8 *self);
extern int func_0202010c(int, int);

int func_ov005_021bd3f0(Ov005_021bf1e8 *self) {
    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov005_021bd1d0(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (func_0201f264() == 0) {
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        if (Script_IsOpen(self->script) == 0) {
            self->script = 0;
            self->unk4 = 4;
            self->unk8 = 0;
        } else {
            func_ov005_021bd0dc(self);
            if (self->unk384 != 0) {
                self->unk4 = 3;
                self->unk8 = 0;
            }
        }
        break;
    case 3:
        func_ov005_021bceec(self);
        if (self->unk8 >= 8) {
            func_ov005_021bda28(&data_ov005_021beb74, self->unk378, 0);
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
    func_0202010c(6, self->unk4);
    self->unk8++;
    return 1;
}
