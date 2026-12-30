#include "game/ov010_shared.h"

extern char data_ov003_021bb224[];
extern int func_ov003_021b7c10(void *self);

int func_ov010_021bf4e4(Ov010_021bf204 *self) {
    if (self->unk10 != 0) {
        func_ov003_021b7c10(data_ov003_021bb224);
    }
    return 1;
}
