#include "../game/ov004_shared.h"
#include "../game/scene2d.h"

int func_ov004_021bb000(Ov004_021bd310 *self) {
    if (self->unk18 >= 60 && self->unk20 != 0) {
        self->unk1C = -((self->unk18 - 60) / 2 % 256);
        REG_BG3OFS = ((-32 - self->unk1C) & 0x1ff) | (0x1aeu << 16);
    }
    self->unk18++;
    return 1;
}
