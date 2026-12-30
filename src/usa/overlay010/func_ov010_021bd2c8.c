#include "../game/ov010_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b5b70(Ov003_021bb224 *self);

int func_ov010_021bd2c8(Ov010_021bf204 *self) {
    if (self->unk10 != 0) {
        func_ov003_021b5b70(&data_ov003_021b9184);
    }
    return 1;
}
