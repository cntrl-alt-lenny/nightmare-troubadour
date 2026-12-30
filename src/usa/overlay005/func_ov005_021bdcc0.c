#include "../game/ov003_shared.h"

typedef struct {
    char pad0[0x14];
    int unk14;
} Unk021bfe0c;

extern int func_ov003_021b5b70(Ov003_021bb224 *self);

int func_ov005_021bdcc0(void *record) {
    Unk021bfe0c *self = record;
    if (self->unk14 != 0) {
        func_ov003_021b5b70(&data_ov003_021b9184);
    }
    return 1;
}
