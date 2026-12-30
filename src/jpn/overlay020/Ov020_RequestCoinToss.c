#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestCoinToss(int player, int slot, int count, int prediction) {
    Ov020_StartPlayerRequest(player, 17, slot, (u8)count | ((u8)prediction << 8));
}
