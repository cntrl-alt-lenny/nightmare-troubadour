#include "game/ov000_shared.h"

extern Ov000_0225cf34 data_ov000_0225cf34;

/* The field has four bits and the value is shifted by twelve, so it is always 0. */
void func_ov000_021c1c6c(int value) {
    data_ov000_0225cf34.unk0_0 = (unsigned int)value << 12;
}
