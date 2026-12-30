#include "../game/ov020_turn_view.h"

int Ov020_IsLastTurnBattle(void) {
    return data_ov020_0227fc6c.unk9f8 == 6;
}
