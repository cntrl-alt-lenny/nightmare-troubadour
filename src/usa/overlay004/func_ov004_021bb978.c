#include "../game/script_player.h"
#include "../game/ov004_shared.h"

extern int func_ov004_021bb194(void *self);

int func_ov004_021bb978(Ov004_021bd310 *self) {
    if (self->script != 0) {
        func_0201ee14(self->script);
        self->script = 0;
    }
    func_ov004_021bb194(self);
    return 1;
}
