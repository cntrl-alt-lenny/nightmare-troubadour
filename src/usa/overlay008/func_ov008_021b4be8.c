#include "../game/script_player.h"
#include "game/types.h"
#include "../game/ov008_shared.h"

extern int func_0202de40(u32 id, int frames);

int func_ov008_021b4be8(Ov008_021b6980 *self) {
    if (self->script != 0) {
        func_0201ee14(self->script);
        self->script = 0;
    }
    func_0202de40(0x8f00000, 0);
    func_0202de40(0x8f00001, 0);
    return 1;
}
