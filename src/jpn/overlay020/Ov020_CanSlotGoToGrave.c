#include "../game/ov020_player.h"

extern int Card_IsToken(int id);

int Ov020_CanSlotGoToGrave(int player, int slot) {
    int cardId = Ov020_GetSlot(player, slot)->card.id;

    if (cardId == 0) {
        return 0;
    }
    if (cardId == 0x16f8) {
        if (~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
            (Ov020_GetSlot(player, slot)->faceUp &
             ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
            return 0;
        }
    }
    if (Card_IsToken(cardId) != 0) {
        return 0;
    }
    return 1;
}
