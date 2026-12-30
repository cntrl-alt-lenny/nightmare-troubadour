#include "../game/script_player.h"
#include "game/types.h"
#include "../game/ov007_shared.h"

extern int func_0202de40(u32 id, int frames);

int func_ov007_021b4c3c(Ov007_021b8e90 *self) {
    if (self->script != 0) {
        func_0201ee14(self->script);
        self->script = 0;
    }
    func_ov007_021b4874(self, 0);
    func_0202de40(0x8f00004, 0);
    return 1;
}
