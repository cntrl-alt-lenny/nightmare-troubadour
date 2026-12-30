#include "../game/ov003_shared.h"

typedef struct {
    char pad0[0x64];
    char *unk64;
} Unk020059a4;

char *func_ov003_021b5860(Ov003_021bb224 *record) {
    Unk020059a4 *self = (Unk020059a4 *)record;
    return self->unk64;
}
