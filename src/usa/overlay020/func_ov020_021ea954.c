#include "../game/ov020_effect.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_021ea954(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int packed = Ov020_GetEquippedSlot(effect->player, effect->slot);

    Ov020_TributeOwnSlot(effect->player, effect->slot);
    Ov020_TributeOwnSlot(packed & 0xff, ((u16)packed >> 8) & 0xff);
    return 1;
}
