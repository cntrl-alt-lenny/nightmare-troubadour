#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);

int Ov020_FitsSlotMaskOfDispel(Ov020Effect *effect, int player, int slot) {
    if (slot < 5 || slot > 10) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Card_GetType(Ov020_GetSlot(player, slot)->card.id) == 0x17) {
        return 0;
    }
    return effect->copy != Ov020_GetSlot(player, slot)->card.index * 2 + Ov020_GetSlot(player, slot)->card.player;
}
