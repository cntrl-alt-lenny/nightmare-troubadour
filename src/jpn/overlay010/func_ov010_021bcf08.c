#include "../game/ov010_shared.h"

int func_ov010_021bcf08(Ov010_021bf204 *self, int value) {
    self->unk14 = value;
    self->unk70 = value >= 0 && value < 0x1f;
    return 1;
}
