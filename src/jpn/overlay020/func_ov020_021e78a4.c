#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_GetSlotSpellCounterCount(int player, int slot);

int func_ov020_021e78a4(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_GetSlotSpellCounterCount(player, slot) != 0;
}
