#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int func_ov020_021e162c(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->card.id == 0x147a;
}
