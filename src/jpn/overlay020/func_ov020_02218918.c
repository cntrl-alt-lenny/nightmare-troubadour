#include "../game/ov020_effect.h"

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

int func_ov020_02218918(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int value;

    if (effect->category != 2) {
        return 0;
    }
    value = Ov020_GetSlotEffectValue(effect->player, 11, effect->id);
    Ov020_QueueRemoveSlotEffect(effect->player, 11, effect->id, 0);
    if (value >= 0) {
        Ov020_AppendEffectChoice(effect, value & 0xff);
        Ov020_AppendEffectChoice(effect, ((u16)value >> 8) & 0xff);
    }
    return 1;
}
