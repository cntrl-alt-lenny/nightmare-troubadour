#include "game/script_player.h"
#include "game/ov007_shared.h"

int func_ov007_021b7c38(Ov007_021b8ecc *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    func_ov007_021b6fdc(self, 0);
    return 1;
}
