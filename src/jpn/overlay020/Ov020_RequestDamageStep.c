#include "../game/ov020_turn_view.h"

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov020_RequestDamageStep(int value) {
    Ov020_StartPlayerRequest(data_ov020_0227f9cc.turnPlayer, 16, (u16)value, 0);
}
