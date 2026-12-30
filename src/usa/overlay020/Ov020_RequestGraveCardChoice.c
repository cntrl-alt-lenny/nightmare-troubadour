#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestGraveCardChoice(int player, int effectId, int filter) {
    Ov020_StartPlayerRequest(player, 14, (u16)effectId, (u16)filter);
}
