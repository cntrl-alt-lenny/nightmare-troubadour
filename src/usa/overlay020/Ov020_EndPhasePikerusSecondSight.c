#include "game/ov020_effect_cards.h"
#include "../game/ov020_end_phase.h"

int Ov020_EndPhasePikerusSecondSight(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov020_UpdateEndPhaseTurnCounter(turnPlayer, PIKERU_S_SECOND_SIGHT, 2);
}
