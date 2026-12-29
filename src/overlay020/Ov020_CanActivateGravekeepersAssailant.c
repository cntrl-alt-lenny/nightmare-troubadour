#include "game/ov020_extra_cards.h"
#include "game/ov020_field_counts.h"

int Ov020_CanActivateGravekeepersAssailant(void) {
    return Ov020_CountFaceUpCards(NECROVALLEY) != 0;
}
