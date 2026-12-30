#include "../game/ov000_curve.h"

typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
} Ov000Flags;

u32 func_ov000_021b4b48(Ov000Flags *flags) {
    return flags->unk0_0;
}
