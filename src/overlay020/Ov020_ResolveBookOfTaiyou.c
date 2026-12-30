#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov020_ResolveBookOfTaiyou(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int location = Ov020_GetTargetSlot(effect, 0);
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;

        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
                Ov020_TryChangePosition(effect, player, slot, 1, 1);
            } else {
                Ov020_FlipCardByEffect(effect, player, slot, 1);
            }
        }
    }
    return 0;
}
