#include "../game/ov020_effect.h"
#include "game/ov020_extra_cards.h"
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateGravekeepersAssailant(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    return Ov020_CountFaceUpCards(NECROVALLEY) != 0;
}
