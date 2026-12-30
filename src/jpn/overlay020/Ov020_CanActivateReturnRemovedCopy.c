#include "../game/ov020_effect.h"

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);

int Ov020_CanActivateReturnRemovedCopy(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int value;
    u16 location;

    if (effect->category != 2) {
        return 0;
    }
    value = Ov020_GetSlotEffectValue(effect->player, 11, effect->id);
    if (value >= 0) {
        location = Ov020_FindCard(value & 0xff);
        if (((location >> 8) & 0xff) == 15) {
            return 1;
        }
    }
    return 0;
}
