#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_ResolveRedirectEffectTarget(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        if (func_ov020_021ca8b8((u8)target, (u8)((u16)target >> 8))->unk0 != 0) {
            previous->targets[0] = effect->targets[0];
        }
    }
    return 0;
}
