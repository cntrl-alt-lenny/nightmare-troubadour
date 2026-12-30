#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestDDDesignatorHandChoice(int player, int effectId, int declaredId) {
    Ov020_StartPlayerRequest(player, 6, (u16)effectId, (u16)declaredId);
}
