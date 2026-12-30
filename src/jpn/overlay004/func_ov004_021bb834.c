#include "../game/ov003_shared.h"
#include "../game/ov004_shared.h"

extern int func_ov003_021b59fc(Ov003_021bb224 *self);

int func_ov004_021bb834(Ov004_021bedd4 *self) {
    if (self->unk4 != 0) {
        func_ov003_021b59fc(&data_ov003_021b8fa4);
    }
    return 1;
}
