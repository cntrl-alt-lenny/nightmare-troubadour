#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c4ba4(int player, int slot);

int Ov020_FitsSlotSkullLair(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        if (effect->targets[1] != 0 && effect->targets[1] == func_ov020_021c4ba4(player, slot)) {
            return 1;
        }
        return 0;
    }
    return 0;
}
