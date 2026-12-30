#include "../game/ov003_shared.h"
#include "../game/ov004_shared.h"

extern int func_ov003_021b5bcc(Ov003_021bb224 *);

int func_ov004_021bb97c(Ov004_021bedd4 *self) {
    if (self->unk4 != 0) {
        func_ov003_021b57fc(&data_ov003_021b8fa4, 0);
        func_ov003_021b5bcc(&data_ov003_021b8fa4);
    }
    return 1;
}
