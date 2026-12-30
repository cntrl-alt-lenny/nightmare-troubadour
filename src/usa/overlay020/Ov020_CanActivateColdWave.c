#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

int Ov020_CanActivateColdWave(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227fc6c.phase != 2) {
        return 0;
    }
    return ((Ov020_GetSlot(effect->player, 11)->flags >> 19) & 1) == 0;
}
