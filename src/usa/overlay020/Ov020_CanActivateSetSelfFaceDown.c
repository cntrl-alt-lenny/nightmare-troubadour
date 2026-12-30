#include "../game/ov020_effect.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);

int Ov020_CanActivateSetSelfFaceDown(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    return Ov020_SlotHasEffect(effect->player, effect->slot, 0x152a) == 0;
}
