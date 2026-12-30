#include "game/card_ids.h"
#include "../game/ov020_end_phase.h"
#include "../game/ov020_events.h"

int Ov020_EndPhaseDestinyBoard(int turnPlayer) {
    return func_ov020_02233710(1 - turnPlayer, DESTINY_BOARD);
}
