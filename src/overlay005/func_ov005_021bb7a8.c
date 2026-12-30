#include "game/ov005_shared.h"

u32 func_ov005_021bb7a8(Ov005_021bb7a8 *self) {
    self->unk1f8 = self->unk1f8 * 0x343fd + 0x269ec3;
    return (self->unk1f8 >> 16) & 0x7fff;
}
