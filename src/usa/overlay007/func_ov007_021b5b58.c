#include "../game/script_player.h"
#include "../game/ov007_shared.h"

int func_ov007_021b5b58(Ov007_021b8ecc *self) {
    if (self->script != 0) {
        func_0201ee14(self->script);
        self->script = 0;
    }
    func_ov007_021b4efc(self, 0);
    return 1;
}
