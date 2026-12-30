#include "game/types.h"
#include "game/ov008_shared.h"

extern int func_0201efbc(void *);
extern int func_0202e214(u32 id, int frames);

int func_ov008_021b6cf4(Ov008_021b6980 *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    func_0202e214(0x8f00000, 0);
    func_0202e214(0x8f00001, 0);
    return 1;
}
