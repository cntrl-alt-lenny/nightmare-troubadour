#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveStopDefense(Ov020Effect *effect) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
            if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                Ov020_TryChangePosition(effect, player, slot, 0, 1);
            } else {
                Ov020_TryChangePosition(effect, player, slot, 1, 1);
            }
        }
    }
    return 0;
}
