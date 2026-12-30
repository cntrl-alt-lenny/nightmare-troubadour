#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestDieRoll(int player, int slot) {
    Ov020_StartPlayerRequest(player, 18, (u16)slot, 0);
}
