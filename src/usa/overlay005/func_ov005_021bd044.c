#include "../game/script_player.h"
#include "../game/ov005_shared.h"

int func_ov005_021bd044(Ov005_021c0a94 *self) {
    if (self->script != 0) {
        func_0201ee14(self->script);
        self->script = 0;
    }
    func_ov005_021bca58(self, 0);
    return 1;
}
