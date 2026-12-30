#include "../game/ov003_shared.h"

extern int func_ov003_021b59fc(Ov003_021bb224 *self);

typedef struct {
    char pad0[0x14];
    int unk14;
} Unk021bfe0c;

int func_ov005_021bdae0(void *record) {
    Unk021bfe0c *self = record;
    if (self->unk14 != 0) {
        func_ov003_021b59fc(&data_ov003_021b8fa4);
    }
    return 1;
}
