#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_FitsSlotCard7(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return effect->id == Ov020_GetSlot(player, slot)->card.id;
    }
    return 0;
}
