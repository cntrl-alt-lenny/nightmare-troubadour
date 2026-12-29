#include "game/types.h"
#include "game/ov020_request.h"

void Ov020_RequestShowSelection(int player, int effectId, int selection) {
    Ov020_StartPlayerRequest(player, 19, (u16)effectId, (u16)selection);
}
