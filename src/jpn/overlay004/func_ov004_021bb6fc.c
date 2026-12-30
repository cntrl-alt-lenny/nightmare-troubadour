#include "../game/ov004_shared.h"
#include "../game/script_player.h"

extern int func_ov004_021bb4b8(Ov004_021bd310 *self);
extern int func_ov004_021bb1d0(Ov004_021bd310 *self);

int func_ov004_021bb6fc(Ov004_021bd310 *self) {
    switch (self->state) {
    case 0:
        if (self->timer == 3) {
            func_ov004_021bb4b8(self);
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 1:
        func_ov004_021bb1d0(self);
        if (Script_IsOpen(self->script) == 0) {
            self->script = 0;
            self->state = 2;
            self->timer = 0;
        }
        break;
    case 2:
        return 0;
    }
    self->timer++;
    return 1;
}
