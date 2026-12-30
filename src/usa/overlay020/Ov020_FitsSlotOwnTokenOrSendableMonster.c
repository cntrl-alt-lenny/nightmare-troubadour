#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsToken(int id);
extern int Ov020_CanSlotGoToGrave(int player, int slot);

int Ov020_FitsSlotOwnTokenOrSendableMonster(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Card_IsToken(Ov020_GetSlot(player, slot)->card.id) != 0) {
        return 1;
    }
    return Ov020_CanSlotGoToGrave(player, slot) != 0;
}
