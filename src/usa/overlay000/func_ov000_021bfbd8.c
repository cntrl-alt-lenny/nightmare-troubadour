#include "../game/ov000_shared.h"

/* The field has four bits and the value is shifted by twelve, so it is always 0. */
void func_ov000_021bfbd8(int value) {
    data_ov000_02273f94.unk0_0 = (unsigned int)value << 12;
}
