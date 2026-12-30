#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestChooseHandCard(int player, int effectId) {
    Ov020_StartPlayerRequest(player, 6, (u16)effectId, 0);
}
