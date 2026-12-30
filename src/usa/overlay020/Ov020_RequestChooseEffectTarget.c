#include "game/types.h"
#include "../game/ov020_request.h"

void Ov020_RequestChooseEffectTarget(int player, int effectId, int value) {
    Ov020_StartPlayerRequest(player, 9, (u16)effectId, (u16)value);
}
