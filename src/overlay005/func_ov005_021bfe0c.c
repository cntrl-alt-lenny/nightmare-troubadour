#include "game/ov003_shared.h"

typedef struct {
    char pad0[0x14];
    int unk14;
} Unk021bfe0c;

extern Ov003_021bb224 data_ov003_021bb224;
extern int func_ov003_021b7c10(Ov003_021b7460 *self);

int func_ov005_021bfe0c(void *record) {
    Unk021bfe0c *self = record;
    if (self->unk14 != 0) {
        func_ov003_021b7c10((Ov003_021b7460 *)&data_ov003_021bb224);
    }
    return 1;
}
