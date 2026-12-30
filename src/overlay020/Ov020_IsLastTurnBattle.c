#include "game/ov020_turn_view.h"

int Ov020_IsLastTurnBattle(void) {
    return data_ov020_0228204c.unk9f8 == 6;
}
