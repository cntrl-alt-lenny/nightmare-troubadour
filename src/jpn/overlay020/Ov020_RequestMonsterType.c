#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestMonsterType(int player, int effectId) {
    Ov020_StartPlayerRequest(player, 10, (u16)effectId, 0);
}
