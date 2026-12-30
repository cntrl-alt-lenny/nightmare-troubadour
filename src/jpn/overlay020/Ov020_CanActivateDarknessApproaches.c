#include "../game/ov020_effect.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_HasDiscardCostCards(int player, int count, int copy, int unk3, int unk4);

int Ov020_CanActivateDarknessApproaches(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    return Ov020_HasDiscardCostCards(effect->player, 2, effect->copy, 0, 0) != 0;
}
