#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestCardPrompt(int player, int effectId) {
    Ov020_StartPlayerRequest(player, 15, (u16)effectId, 0);
}
