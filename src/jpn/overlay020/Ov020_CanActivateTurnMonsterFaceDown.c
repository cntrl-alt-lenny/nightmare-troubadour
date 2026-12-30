#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

/* The parameters are not used. */
int Ov020_CanActivateTurnMonsterFaceDown(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    return Ov020_CountActiveCards(0x135d) == 0;
}
