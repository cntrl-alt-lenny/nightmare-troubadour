#include "../game/script_player.h"
#include "../game/ov007_shared.h"

int func_ov007_021b5a58(Ov007_021b8ecc *self) {
    if (self->script != 0) {
        func_0201edcc(self->script);
        self->script = 0;
    }
    func_ov007_021b4dfc(self, 0);
    return 1;
}
