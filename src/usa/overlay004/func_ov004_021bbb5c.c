#include "../game/ov003_shared.h"
#include "../game/ov004_shared.h"

extern int func_ov003_021b5d78(Ov003_021bb224 *);

int func_ov004_021bbb5c(Ov004_021bedd4 *self) {
    if (self->unk4 != 0) {
        func_ov003_021b5970(&data_ov003_021b9184, 0);
        func_ov003_021b5d78(&data_ov003_021b9184);
    }
    return 1;
}
