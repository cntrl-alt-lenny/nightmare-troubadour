#include "../game/ov020_effect.h"

extern int func_ov020_021bb9f0(int player, int slot);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_StartWaveMotionCannon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    effect->targets[1] = func_ov020_021bb9f0(effect->player, effect->slot);
    Ov020_SendSlotToGrave(effect, effect->player, effect->slot);
    return 1;
}
