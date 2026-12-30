#include "game/ov003_shared.h"
#include "game/ov004_shared.h"

extern Ov003_021bb224 data_ov003_021bb224;
extern int func_ov003_021b7a10(Ov003_021bb224 *, int);
extern int func_ov003_021b7e18(Ov003_021bb224 *);

int func_ov004_021bdc8c(Ov004_021bedd4 *self) {
    if (self->unk4 != 0) {
        func_ov003_021b7a10(&data_ov003_021bb224, 0);
        func_ov003_021b7e18(&data_ov003_021bb224);
    }
    return 1;
}
