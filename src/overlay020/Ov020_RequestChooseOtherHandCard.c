#include "game/types.h"
#include "game/ov020_request.h"

void Ov020_RequestChooseOtherHandCard(int player, int effectId, int reveal) {
    Ov020_StartPlayerRequest(player, 6, (u16)effectId, (u16)reveal);
}
