#include "game/ov010_shared.h"
#include "game/ov003_shared.h"

extern Ov003_021bb224 data_ov003_021bb224;
extern int func_ov003_021b7c10(Ov003_021b7460 *self);

int func_ov010_021bf4e4(Ov010_021bf204 *self) {
    if (self->unk10 != 0) {
        func_ov003_021b7c10((Ov003_021b7460 *)&data_ov003_021bb224);
    }
    return 1;
}
