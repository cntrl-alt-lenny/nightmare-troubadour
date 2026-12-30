#include "game/ov004_shared.h"

extern int func_0201efbc(void *);
extern int func_ov004_021bd2c4(void *self);

int func_ov004_021bdaa8(Ov004_021bd310 *self) {
    if (self->script != 0) {
        func_0201efbc(self->script);
        self->script = 0;
    }
    func_ov004_021bd2c4(self);
    return 1;
}
