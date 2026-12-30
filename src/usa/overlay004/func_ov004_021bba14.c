#include "../game/ov003_shared.h"
#include "../game/ov004_shared.h"

extern int func_ov003_021b5b70(Ov003_021bb224 *self);

int func_ov004_021bba14(Ov004_021bedd4 *self) {
    if (self->unk4 != 0) {
        func_ov003_021b5b70(&data_ov003_021b9184);
    }
    return 1;
}
