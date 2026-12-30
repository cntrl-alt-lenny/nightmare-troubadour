#include "game/types.h"
#include "game/ov020_request.h"

void Ov020_RequestCardListChoice(int player, int effectId, int value) {
    Ov020_StartPlayerRequest(player, 15, (u16)effectId, (u16)value);
}
