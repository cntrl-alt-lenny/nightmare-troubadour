#include "../game/ov020_turn_view.h"

int Ov020_IsLastTurnBattle(void) {
    return data_ov020_0227f9cc.unk9f8 == 6;
}
