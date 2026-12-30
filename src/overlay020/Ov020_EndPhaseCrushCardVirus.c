#include "game/card_ids.h"
#include "game/ov020_end_phase.h"

int Ov020_EndPhaseCrushCardVirus(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov020_UpdateEndPhaseTurnCounter(turnPlayer, CRUSH_CARD_VIRUS, 3);
}
