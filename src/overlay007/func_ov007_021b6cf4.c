#include "game/types.h"
#include "game/ov007_shared.h"

extern int func_0201efbc(void *);
extern int func_0202e214(u32 id, int frames);

int func_ov007_021b6cf4(Ov007_021b8e90 *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    func_ov007_021b692c(self, 0);
    func_0202e214(0x8f00004, 0);
    return 1;
}
