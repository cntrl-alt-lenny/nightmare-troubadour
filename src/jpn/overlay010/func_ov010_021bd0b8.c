#include "../game/ov010_shared.h"
#include "../game/ov003_shared.h"

extern int func_ov003_021b59fc(Ov003_021bb224 *self);

int func_ov010_021bd0b8(Ov010_021bf204 *self) {
    if (self->unk10 != 0) {
        func_ov003_021b59fc(&data_ov003_021b8fa4);
    }
    return 1;
}
