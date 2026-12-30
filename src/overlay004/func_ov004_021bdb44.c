#include "game/ov003_shared.h"
#include "game/ov004_shared.h"

extern Ov003_021bb224 data_ov003_021bb224;
extern int func_ov003_021b7c10(Ov003_021b7460 *);

int func_ov004_021bdb44(Ov004_021bedd4 *self) {
    if (self->unk4 != 0) {
        func_ov003_021b7c10((Ov003_021b7460 *)&data_ov003_021bb224);
    }
    return 1;
}
