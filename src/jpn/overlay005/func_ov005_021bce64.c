#include "../game/script_player.h"
#include "../game/ov005_shared.h"

int func_ov005_021bce64(Ov005_021c0a94 *self) {
    if (self->script != 0) {
        func_0201edcc(self->script);
        self->script = 0;
    }
    func_ov005_021bc878(self, 0);
    return 1;
}
