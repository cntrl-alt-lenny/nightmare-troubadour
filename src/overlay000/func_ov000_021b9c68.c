#include "game/ov000_shared.h"

typedef union {
    short s;
    u16 u;
} FillValue;

extern void MIi_CpuClear16(u16 value, void *dest, u32 size);

void func_ov000_021b9c68(Ov000_021b8e24 *dest) {
    FillValue fill;

    fill.s = 0;
    MIi_CpuClear16(fill.u, dest, 0x24);
}
