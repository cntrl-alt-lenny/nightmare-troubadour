#include "game/ov020_effect.h"
#include "game/ov020_field_counts.h"

/* The parameters are not used. */
int Ov020_CanActivateTurnMonsterFaceDown(Ov020Effect *effect, Ov020Effect *previous) {
    return Ov020_CountActiveCards(0x135d) == 0;
}
