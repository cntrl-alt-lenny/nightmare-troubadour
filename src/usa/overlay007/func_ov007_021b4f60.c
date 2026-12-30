#include "../game/ov007_shared.h"

typedef unsigned int u32;

int func_ov007_021b4f60(Ov007_021b8ecc *self) {
    self->unk20 = self->unk20 * 0x343fd + 0x269ec3;
    return (self->unk20 >> 16) & 0x7fff;
}
