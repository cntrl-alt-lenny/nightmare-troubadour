#include "../game/ov020_events.h"

extern void func_ov020_021de29c(int queue, u32 packed, int copy, u32 value);

int func_ov020_021de258(u32 packed, u16 copy, int value) {
    if (Ov020_CheckPackedEffectActivation(packed, copy, value) == 0) {
        return 0;
    }
    func_ov020_021de29c(0, packed, copy, value);
    return 1;
}
