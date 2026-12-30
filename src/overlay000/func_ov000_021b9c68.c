#include "game/ov000_shared.h"

typedef union {
    short s;
    u16 u;
} FillValue;

extern void func_0204aab8(u16 value, void *dest, u32 size);

void func_ov000_021b9c68(Ov000_021b8e24 *dest) {
    FillValue fill;

    fill.s = 0;
    func_0204aab8(fill.u, dest, 0x24);
}
